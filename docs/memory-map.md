<!-- Memory layout reference: define physical and virtual regions, page flags, address-space sharing, MMIO mappings, and invariants. Record decisions as they become final. -->

# Memory Map

This document defines how physical and virtual memory are organised in TinyOS. Every address used in the kernel must be consistent with this file. If you change a value, update it here first.

---

## 1. Physical memory

Physical memory layout is given by the bootloader (Limine memory map). Typical entry types:

| Type | Meaning | Kernel action |
|---|---|---|
| Usable | Free RAM | Managed by the PMM |
| Reserved | Firmware or hardware | Never touch |
| ACPI reclaimable | ACPI tables | Keep until tables are parsed, then may be freed |
| ACPI NVS | ACPI non-volatile storage | Never touch |
| Bad memory | Defective RAM | Never touch |
| Bootloader reclaimable | Bootloader data | Free only after the kernel copied what it needs |
| Kernel and modules | Kernel image and initramfs | Keep mapped, do not free |
| Framebuffer | Video memory | Map as write-combining if possible |

### Physical rules
- Frame size: **4096 bytes**.
- Frame 0 (address `0x0`) is never handed out.
- The first 1 MiB is not used for general allocation (legacy hardware area).
- The PMM tracks only usable regions.
- The PMM bitmap itself is placed in usable memory and marked used.
- PMM functions return and accept **physical addresses**.

---

## 2. Virtual address space

x86_64 uses 48-bit canonical addresses. The address space is split into a lower half (user) and an upper half (kernel), with a non-canonical hole in the middle.

```
0x0000_0000_0000_0000  ┌────────────────────────────┐
                       │ Unmapped (NULL guard)      │  first page never mapped
0x0000_0000_0000_1000  ├────────────────────────────┤
                       │                            │
0x0000_0000_0040_0000  │ User program image         │  .text .rodata .data .bss
                       │ (ELF load address)         │
                       │                            │
                       │ User heap (grows up)       │  via sbrk
                       │                            │
                       │          ...               │
                       │                            │
                       │ User stack (grows down)    │
0x0000_7FFF_FFFF_F000  ├────────────────────────────┤  stack top
0x0000_8000_0000_0000  │ ──── non-canonical hole ── │
0xFFFF_8000_0000_0000  ├────────────────────────────┤
                       │ HHDM: direct map of all    │  virt = phys + HHDM_OFFSET
                       │ physical memory            │  (offset provided by Limine)
                       ├────────────────────────────┤
0xFFFF_C000_0000_0000  │ Kernel heap region         │  grows up, mapped on demand
                       ├────────────────────────────┤
                       │ Kernel stacks region       │  one stack per task + guard pages
                       ├────────────────────────────┤
0xFFFF_FFFF_8000_0000  │ Kernel image (higher half) │  .text .rodata .data .bss
                       └────────────────────────────┘
```

> The HHDM base is chosen by Limine. Always read it from the bootloader response; never hard-code it. The addresses above for heap and stacks are TinyOS choices and may be adjusted, but they must stay in the upper half and not overlap.

---

## 3. Regions in detail

### 3.1 Kernel image
- Linked at `0xFFFFFFFF80000000` (top 2 GiB) using `-mcmodel=kernel`.
- Sections are page aligned and mapped with distinct permissions:

| Section | Permissions |
|---|---|
| `.text` | read + execute |
| `.rodata` | read only |
| `.data`, `.bss` | read + write, no execute |

### 3.2 HHDM (direct map)
- Maps all physical RAM at `phys + HHDM_OFFSET`.
- Lets the kernel access any physical frame (page tables, DMA buffers, user pages) without temporary mappings.
- Helpers: `phys_to_virt(p)` and `virt_to_phys(v)` (only valid for HHDM addresses).

### 3.3 Kernel heap
- Starts at the heap base and grows upward.
- Backed by frames from the PMM, mapped by the VMM.
- Never shrinks at first (simple), shrinking is an optional improvement.

### 3.4 Kernel stacks
- Each task has a kernel stack of **16 KiB** (4 pages).
- Each stack has an **unmapped guard page** below it so overflow causes a clean page fault instead of silent corruption.
- Special stacks: double-fault IST stack, interrupt IST stacks (separate, fixed size).

### 3.5 User space
- Starts at `0x400000` for the program image (matches the user linker script).
- User stack: top at `0x7FFFFFFFF000`, initial size 64 KiB, grows down up to a limit (for example 8 MiB).
- User heap: starts after the highest loaded segment, grows with `sbrk`.
- Page 0 is never mapped, so NULL dereferences fault.

---

## 4. Page table structure

4-level paging:

```
Virtual address (48 bits):
 | 63..48 sign ext | 47..39 PML4 | 38..30 PDPT | 29..21 PD | 20..12 PT | 11..0 offset |
```

- Each table has 512 entries of 8 bytes (one 4 KiB page).
- `CR3` holds the physical address of the active PML4.

### Page flags used

| Flag | Bit | Meaning |
|---|---|---|
| Present (P) | 0 | Entry is valid |
| Writable (RW) | 1 | Writes allowed |
| User (US) | 2 | Ring 3 may access |
| Write-through (PWT) | 3 | Cache policy |
| Cache disable (PCD) | 4 | Cache policy (MMIO) |
| Accessed (A) | 5 | Set by CPU on access |
| Dirty (D) | 6 | Set by CPU on write |
| Huge (PS) | 7 | 2 MiB or 1 GiB page |
| Global (G) | 8 | Not flushed on CR3 reload |
| No-execute (NX) | 63 | Code execution forbidden (needs `EFER.NXE`) |

Rules:
- For a user page, the **User bit must be set at every level** (PML4, PDPT, PD, PT).
- Kernel pages never have the User bit.
- Any page that is writable should be NX unless it is explicitly code.
- W^X: a page is never both writable and executable.

---

## 5. Address spaces

| Item | Per process | Shared |
|---|---|---|
| PML4 | yes | no |
| User half (entries 0-255) | private | no |
| Kernel half (entries 256-511) | copied | yes, same kernel mappings in every PML4 |
| Kernel stack | one per task | no |

Creating a process:
1. Allocate a new PML4 frame.
2. Copy kernel half entries from the kernel PML4.
3. Map ELF segments, user stack.
4. Store the PML4 physical address in the process structure.

Switching tasks: load the new `CR3` only if the PML4 differs.

---

## 6. Special physical addresses and MMIO

| Address | Device | Notes |
|---|---|---|
| `0xB8000` | VGA text buffer | Legacy, not used when a framebuffer is present |
| Framebuffer base | From Limine | Map through HHDM or a dedicated mapping |
| `0xFEE00000` | Local APIC registers | Default, later milestone |
| `0xFEC00000` | I/O APIC registers | Default, later milestone |
| Port `0x3F8` | COM1 serial | Port I/O, not memory |
| Port `0x60`/`0x64` | PS/2 keyboard | Port I/O |
| Port `0x40`-`0x43` | PIT timer | Port I/O |

MMIO pages must be mapped uncached (PCD set).

---

## 7. Invariants (check these in self-tests)

1. Every mapped user page has the User bit at all levels.
2. No page is both writable and executable.
3. The PMM never returns the same frame twice without a free in between.
4. `virt_to_phys(phys_to_virt(p)) == p` for all valid physical addresses.
5. Kernel stacks are 16-byte aligned at function entry per the ABI.
6. Frame 0 is never allocated.
7. The sum of used + free frames equals total usable frames.

---

## 8. Open decisions (fill in as the project advances)

- [ ] Final kernel heap base address
- [ ] Kernel stack region base and size per task
- [ ] Maximum user stack size
- [ ] Use of huge pages for the HHDM
- [ ] Whether to implement copy-on-write fork