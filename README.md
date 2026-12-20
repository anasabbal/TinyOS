<!-- Project guide: explain TinyOS goals, supported architecture/toolchain, repository map, build and run workflow, testing/debugging, roadmap, and links to the detailed docs. Keep claims synchronized with implemented features. -->

# AxonOS

A small, educational, 64-bit operating system built from scratch.
Kernel and userland in **C** (plus a little **NASM** assembly). Host-side tooling in **Go**.
Boots on **x86_64** under **QEMU** using the **Limine** bootloader.

> Rule of the project: **if you cannot see it on the serial console, it does not exist.**

---

## Table of contents

1. [Vision, goals, non-goals](#1-vision-goals-non-goals)
2. [Language and technology decisions](#2-language-and-technology-decisions)
3. [Development environment setup](#3-development-environment-setup)
4. [Architecture overview](#4-architecture-overview)
5. [Memory layout](#5-memory-layout)
6. [Repository layout](#6-repository-layout)
7. [Module guide (detailed)](#7-module-guide-detailed)
8. [Syscall ABI and table](#8-syscall-abi-and-table)
9. [Build system](#9-build-system)
10. [Go tools (host side)](#10-go-tools-host-side)
11. [Testing strategy](#11-testing-strategy)
12. [Debugging guide](#12-debugging-guide)
13. [Roadmap and milestones](#13-roadmap-and-milestones)
14. [Common bugs and how to recognise them](#14-common-bugs-and-how-to-recognise-them)
15. [Coding rules and workflow](#15-coding-rules-and-workflow)
16. [Resources](#16-resources)
17. [Glossary](#17-glossary)

---

## 1. Vision, goals, non-goals

### Vision
Understand how a computer really works by building every layer yourself: boot, CPU setup, memory, processes, system calls, files, shell.

### Goals
- Boot to a working shell inside QEMU.
- Preemptive multitasking with a round-robin scheduler.
- Kernel/user separation (ring 0 / ring 3) with virtual memory per process.
- System calls, ELF program loading, a virtual file system, an initramfs and one real on-disk file system.
- Every module documented, tested and small enough to read in one sitting.

### Non-goals (until Milestone M11 is complete)
- Real hardware support, SMP (multi-core), networking, USB, GUI, sound.
- POSIX compliance or running Linux binaries.
- Security hardening beyond basic user/kernel separation.

---

## 2. Language and technology decisions

| Layer | Language / tool | Reason |
|---|---|---|
| Entry stubs, interrupt stubs, context switch, syscall entry | NASM (x86_64) | The CPU requires instructions C cannot express |
| Kernel | C11, freestanding | No runtime needed, total control, all references use C |
| Kernel-side utilities | C | Same ABI |
| libc and user programs | C | Share headers with the kernel syscall list |
| Disk image builder, initramfs packer, test runner, serial monitor | **Go** | Runs on your laptop, great standard library for files, archives, processes |
| Optional later experiments | freestanding C++ or TinyGo | See below |

### Why the kernel is not written in Go
Go needs a runtime: a garbage collector, a goroutine scheduler, stack growth and a heap. All of it assumes an OS exists below. On bare metal you would have to build that runtime support yourself before `main` can run. It has been done (MIT's *Biscuit*, the hobby project *gopher-os*), but it is its own large project. So: **C for the kernel, Go for tools**. Running Go programs *inside* LeirOS is a stretch goal that would require porting the Go runtime to your syscall ABI, or using TinyGo.

### Why C and not C++ first
C++ needs `new`/`delete`, global constructors, optionally exceptions and RTTI. You can do freestanding C++ (`-fno-exceptions -fno-rtti`) later, but it adds distractions while learning the fundamentals.

### Fixed choices
- **Architecture:** x86_64 long mode, 4-level paging, 4 KiB pages
- **Bootloader:** Limine (Limine boot protocol)
- **Kernel model:** monolithic, higher-half kernel
- **Emulator:** `qemu-system-x86_64`, machine type `q35`
- **Build:** GNU Make
- **Image format:** ISO (hybrid BIOS/UEFI via Limine) for the boot disk, raw image for the data disk

---

## 3. Development environment setup

Tested layout assumes Ubuntu/Debian Linux.

### 3.1 Packages
```
sudo apt install build-essential nasm qemu-system-x86 xorriso mtools gdb \
                 bison flex libgmp3-dev libmpc-dev libmpfr-dev texinfo \
                 git golang
```

### 3.2 Cross-compiler (`x86_64-elf-gcc`)
Do **not** use your host `gcc` to build the kernel. Build a cross-compiler targeting `x86_64-elf` (binutils + GCC), installed to `$HOME/opt/cross`, and add `$HOME/opt/cross/bin` to `PATH`. Follow the OSDev guide *GCC Cross-Compiler* (see resources). Alternative: use `clang` with `--target=x86_64-unknown-none-elf` and `ld.lld`.

### 3.3 Limine
Clone the Limine binary release branch, build the `limine` host tool, and keep `limine-bios.sys`, `limine-bios-cd.bin`, `limine-uefi-cd.bin`, `BOOTX64.EFI` for ISO creation. Start from the official **limine-c-template** repo to see a working minimal kernel.

### 3.4 Verify
```
x86_64-elf-gcc --version
nasm -v
qemu-system-x86_64 --version
go version
```

### 3.5 Required compiler flags for the kernel
```
-ffreestanding -fno-stack-protector -fno-pic -fno-pie -fno-lto
-mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mcmodel=kernel
-Wall -Wextra -Werror -std=gnu11 -O2 -g
```
Linker: `-nostdlib -static -z max-page-size=0x1000 -T linker.ld`

Why each matters:
- `-mno-red-zone`: interrupts would corrupt the 128-byte red zone below the stack pointer.
- `-mno-sse*`: the kernel must not touch SIMD registers until you save/restore FPU state.
- `-mcmodel=kernel`: code lives in the top 2 GiB of the address space (higher half).

---

## 4. Architecture overview

```
+---------------------------------------------------------------+
|                     USER SPACE (ring 3)                       |
|   shell      init      ls cat echo ...      libc              |
+------------------------------+--------------------------------+
                               |  syscall / sysret
+------------------------------v--------------------------------+
|                     KERNEL SPACE (ring 0)                     |
|                                                               |
|  syscall dispatch   |  scheduler + processes  |  IPC (pipes)  |
|  VFS  -> initramfs, FAT32, devfs                              |
|  memory manager: PMM -> VMM -> kernel heap                    |
|  drivers: serial, console, timer, keyboard, disk              |
|  CPU: GDT, TSS, IDT, exceptions, IRQs                         |
+------------------------------+--------------------------------+
|                 Limine bootloader (BIOS/UEFI)                 |
+------------------------------+--------------------------------+
|                    CPU, RAM, devices (QEMU)                   |
+---------------------------------------------------------------+
```

### Boot sequence
1. Firmware loads Limine. Limine reads `limine.conf`, loads the kernel ELF and the initramfs module.
2. Limine switches to long mode, sets up paging with a higher-half kernel mapping and a direct map of physical memory (HHDM), then jumps to the kernel entry.
3. Kernel entry (`kmain`): serial, console, GDT/TSS, IDT, PMM, VMM, heap, timer, keyboard, scheduler, VFS, load `/init`.
4. `/init` starts the shell.

### Layering rules
- Upper layers call lower layers, never the reverse (except through callbacks/interrupts registered explicitly).
- Drivers register with subsystems (console, VFS, block layer). Subsystems never include driver headers.
- All cross-module APIs are declared in `kernel/include/`.

---

## 5. Memory layout

### Physical memory
Given by the Limine memory map (usable, reserved, ACPI, bootloader-reclaimable, framebuffer, kernel). The PMM manages only *usable* regions in 4 KiB frames.

### Virtual address space (64-bit, canonical addresses)

```
0x0000_0000_0000_0000 - 0x0000_7FFF_FFFF_FFFF   User space (128 TiB)
   0x0000_0000_0040_0000   user program load address (example)
   0x0000_7FFF_FFFF_F000   user stack top (grows down)
(non-canonical hole)
0xFFFF_8000_0000_0000 -                         HHDM: direct map of all physical RAM
                                                (address = phys + hhdm_offset, from Limine)
0xFFFF_FFFF_8000_0000 -                         Kernel image (higher half, -mcmodel=kernel)
0xFFFF_C000_0000_0000 -                         Kernel heap region (your choice, document it)
```
Document the final choices in `docs/memory-map.md`. Every process has its own PML4; the upper half (kernel) entries are copied into every new PML4.

---

## 6. Repository layout

```
leiros/
├── README.md
├── LICENSE
├── Makefile
├── limine.conf
├── linker.ld
├── docs/
│   ├── architecture.md
│   ├── memory-map.md
│   ├── syscall-table.md
│   ├── roadmap.md
│   ├── resources.md
│   └── coding-style.md
├── boot/                      # Limine config glue, early entry
├── kernel/
│   ├── include/               # public headers of every module
│   ├── lib/                   # kprintf, string, bitmap, list, panic, assert
│   ├── arch/x86_64/           # GDT, TSS, IDT, ISR/IRQ stubs, CPU helpers, port I/O, MSR
│   ├── init/                  # kmain and boot-order logic
│   ├── mm/
│   │   ├── pmm/
│   │   ├── vmm/
│   │   └── heap/
│   ├── drivers/
│   │   ├── serial/
│   │   ├── console/
│   │   ├── timer/
│   │   ├── keyboard/
│   │   └── disk/
│   ├── sched/
│   ├── syscall/
│   ├── loader/                # ELF loader
│   ├── fs/
│   │   ├── vfs/
│   │   ├── initramfs/
│   │   └── fat32/
│   └── ipc/
├── libc/
├── user/
│   ├── init/
│   ├── shell/
│   └── coreutils/
├── tools/                     # Go
│   ├── mkimage/
│   ├── mkinitramfs/
│   ├── testrunner/
│   └── serialmon/
├── tests/
├── scripts/
└── build/                     # generated, in .gitignore
```

Every folder has its own `README.md`.

---

## 7. Module guide (detailed)

Each module below lists: **purpose**, **concepts to learn**, **what to build**, **definition of done**, **pitfalls**.

### 7.1 `boot/`, boot and entry (M0)
- **Purpose:** get from firmware to `kmain` with a known machine state.
- **Concepts:** BIOS vs UEFI, long mode, Limine protocol requests (memory map, HHDM, framebuffer, modules, RSDP), higher-half kernels, linker scripts, ELF sections.
- **Build:**
  - `limine.conf` (kernel path, initramfs module path, protocol)
  - `linker.ld` placing the kernel at `0xFFFFFFFF80000000` with `.text`, `.rodata`, `.data`, `.bss`
  - Limine request structures in one file, and a tiny entry that calls `kmain`
  - Make target producing a bootable ISO
- **Done when:** QEMU boots the ISO and the kernel enters `kmain` (halt loop is fine, verify with GDB).
- **Pitfalls:** forgetting `.bss` is zeroed by you or the loader; missing Limine request markers; wrong linker address; BIOS vs UEFI ISO parts missing.

### 7.2 `kernel/lib/`, kernel library (M1)
- **Purpose:** the "standard library" you do not have.
- **Build:** `memcpy`, `memmove`, `memset`, `memcmp`, `strlen`, `strcmp`, `strncpy`; `kprintf` (supports `%d %u %x %p %s %c %lu %llx %%`, width and zero padding); `panic()` that prints a message and halts; `assert`; bitmap helpers; intrusive linked list; ring buffer; spinlock (needed even single-core because interrupts can re-enter).
- **Done when:** `kprintf` prints correct output for a table of known cases in a self-test.
- **Pitfalls:** GCC may emit calls to `memcpy/memset/memmove/memcmp` on its own, so you must provide all four. Printing 64-bit numbers needs care.

### 7.3 `kernel/drivers/serial/` and `console/` (M1)
- **Purpose:** output you can see and capture.
- **Concepts:** x86 port I/O (`in`/`out`), 16550 UART registers (COM1 at `0x3F8`), baud divisor, line status register, framebuffer pixel format and pitch, bitmap fonts (PSF).
- **Build:** serial init, `serial_putc`, `serial_puts`; console layer that fans out to serial and framebuffer; later a scrolling framebuffer text console with a PSF font.
- **Done when:** `kprintf("Hello from LeirOS\n")` appears in the terminal via `-serial stdio` and on the QEMU screen.
- **Pitfalls:** polling the transmit-empty bit; pitch is not equal to width times bytes per pixel.

### 7.4 `kernel/arch/x86_64/`, CPU setup (M2)
- **Purpose:** take control of the CPU from the bootloader.
- **Concepts:** privilege rings, segmentation in long mode, GDT entries, TSS and `rsp0`, IST stacks, IDT gate descriptors, exceptions vs IRQs vs software interrupts, error codes, page-fault `CR2`.
- **Build:**
  - GDT: null, kernel code `0x08`, kernel data `0x10`, user data `0x18`, user code `0x20`, TSS. This order matters for `syscall/sysret`.
  - TSS with `rsp0` and an IST stack for double fault.
  - IDT with 256 entries; stubs for exceptions 0-31 (some push an error code, some do not, so normalise it) and for IRQs 32-47.
  - Common ISR handler that saves all general registers into a frame struct and calls C.
  - Exception handler that prints vector, error code, `RIP`, `CR2`, registers and a stack dump, then halts.
- **Done when:** deliberately dividing by zero, dereferencing NULL and executing `int3` each produce a readable dump instead of a triple fault.
- **Pitfalls:** not reloading segment registers after `lgdt` (needs a far return); misaligned stack at call sites; forgetting `cld`; wrong frame layout between assembly and C.

### 7.5 `kernel/drivers/timer/`, interrupts and timer (M3)
- **Purpose:** a heartbeat for scheduling and time.
- **Concepts:** legacy 8259 PIC (remap IRQs to vectors 32+, then mask it), PIT at 1193182 Hz with a divisor, EOI, later LAPIC and IOAPIC with ACPI MADT, LAPIC timer calibration.
- **Build:** PIT driver at 100 or 1000 Hz, tick counter, `uptime_ms()`, `sleep_ms()` (busy-wait first), callback hook for the scheduler.
- **Done when:** a line is printed every second showing the tick count and it is accurate against a stopwatch.
- **Pitfalls:** missing EOI stops further interrupts; interrupts left disabled (`sti`); forgetting to remap the PIC so IRQ 0 collides with exception vectors.

### 7.6 `kernel/mm/pmm/`, physical memory manager (M4)
- **Purpose:** hand out and take back 4 KiB physical frames.
- **Concepts:** memory map types, bitmap allocator vs free-list stack, alignment, HHDM access to physical memory.
- **Build:** parse Limine memory map; bitmap sized for the highest usable address; mark everything used, then free usable regions; reserve the bitmap itself; `pmm_alloc_frame()`, `pmm_free_frame()`, `pmm_alloc_contiguous(n)`, stats (total/used/free).
- **Done when:** allocate 1000 frames, free them, and stats return to the same numbers; stats match the QEMU `-m` size roughly.
- **Pitfalls:** treating bootloader-reclaimable memory as free too early; frame 0 should be reserved; returning physical vs virtual addresses inconsistently (decide and document: PMM returns physical).

### 7.7 `kernel/mm/vmm/`, virtual memory manager (M4)
- **Purpose:** control address spaces.
- **Concepts:** 4-level page tables (PML4, PDPT, PD, PT), page flags (present, writable, user, no-execute, global), TLB and `invlpg`, `CR3`, page faults, copy-on-write (later), demand paging (later).
- **Build:** `vmm_map(pml4, virt, phys, flags)`, `vmm_unmap`, `vmm_translate`, create/destroy address space, clone kernel half into new PML4, page-fault handler that reports faulting address and reason, enable NX via EFER.
- **Done when:** map a fresh frame at a chosen address, write and read back; touching an unmapped address prints a clear page-fault report.
- **Pitfalls:** allocating page tables while holding assumptions about mapping; forgetting to flush TLB; mapping with wrong flags at intermediate levels (user bit must be set on every level for user pages).

### 7.8 `kernel/mm/heap/`, kernel heap (M4)
- **Purpose:** `kmalloc` and `kfree`.
- **Build in stages:** (1) bump allocator, (2) free-list with block headers, splitting and coalescing, (3) optional slab/size classes.
- **Done when:** a stress test of thousands of random-size allocations and frees leaves no leaks and no corruption (use canaries around blocks in debug builds).
- **Pitfalls:** alignment (16 bytes); heap growth when out of pages; double free detection.

### 7.9 `kernel/drivers/keyboard/` (M5)
- **Concepts:** PS/2 controller ports `0x60` data and `0x64` status/command, scancode set 1, make and break codes, modifier state (Shift, Ctrl, Caps), IRQ 1.
- **Build:** IRQ handler reads the scancode, translates to a keycode and then to ASCII with a US layout table, pushes to a ring buffer; `kbd_getchar()` blocks until input.
- **Done when:** typed characters echo on screen including Shift and Backspace.
- **Pitfalls:** reading the port in the wrong place and losing bytes; extended `0xE0` prefix scancodes.

### 7.10 `kernel/sched/`, processes and scheduler (M6)
- **Purpose:** run many things "at once".
- **Concepts:** process vs thread, process control block (PCB), kernel stack per task, context switch (save callee-saved `rbx rbp r12-r15` and `rsp`), run queue, preemption on timer tick, states (ready, running, blocked, zombie), idle task, sleep/wakeup, wait queues.
- **Build:** `task_t` struct; `task_create(entry, arg)`; assembly `switch_to(old, new)`; round-robin scheduler invoked from the timer; `yield()`, `sleep()`, `block()/wake()`; idle task using `hlt`.
- **Done when:** three kernel threads printing different letters interleave forever without crashing for 10 minutes.
- **Pitfalls:** switching while holding a lock; first-switch stack setup (a new task's stack must look like it was already switched out); not updating TSS `rsp0` when switching tasks; reentrancy through the timer interrupt.

### 7.11 `kernel/syscall/` and user mode (M7)
- **Concepts:** `syscall`/`sysret` instructions, MSRs (`EFER.SCE`, `STAR`, `LSTAR`, `SFMASK`), swapping to the kernel stack, saving user registers, validating user pointers, `copy_from_user` / `copy_to_user`.
- **Build:** syscall entry stub; dispatcher indexed by number; first syscalls `write`, `exit`, `getpid`; helper to enter ring 3 (`iretq` or `sysretq`) with a user stack and entry point; user-pointer validation.
- **Done when:** a tiny user program (embedded blob first) calls `write` and the text appears; a user program touching kernel memory is killed instead of crashing the kernel.
- **Pitfalls:** user pointer trust (never dereference without checking); `rcx` and `r11` are clobbered by `syscall`; wrong `STAR` selector arithmetic; running user code on the user stack with interrupts using it (use TSS `rsp0`).

### 7.12 `kernel/loader/`, ELF loader (M8)
- **Concepts:** ELF64 header, program headers, `PT_LOAD` segments, entry point, static linking, user linker script.
- **Build:** validate magic/class/machine; for each `PT_LOAD` map pages in the process address space, copy file data, zero the remainder (`.bss`); set up the user stack with `argc/argv`; create the process and start it.
- **Done when:** `/init` built as a normal ELF in `user/init/` is loaded from the initramfs and runs.
- **Pitfalls:** segments not page aligned; permissions (do not map code writable); forgetting to zero `.bss`.

### 7.13 `kernel/fs/vfs/` and `fs/initramfs/` (M8)
- **Concepts:** inode/vnode, dentry, mount points, file descriptor table per process, open file objects, `read/write/open/close/lseek/readdir/stat`, path resolution, device files.
- **Build:** VFS with an operations table per file system; mount table; fd table; path walker; `initramfs` driver reading a **tar (ustar)** archive from the Limine module (read-only); `devfs` exposing `/dev/console` and `/dev/null`.
- **Done when:** `open("/hello.txt")` and `read` return the right bytes from the ramdisk; `/dev/console` write works.
- **Pitfalls:** tar header octal sizes and 512-byte padding; path normalisation (`.`, `..`, double slashes); lifetime of open files after process exit.

### 7.14 `kernel/drivers/disk/` and `fs/fat32/` (M10)
- **Concepts:** block devices, sectors, ATA PIO (easy first step) vs AHCI vs virtio-blk (later), MBR partition table, FAT32 BPB, FAT chains, directory entries, long file names, caching.
- **Build:** block device interface (`read_sectors`, `write_sectors`); ATA PIO driver; FAT32 read first, then write (create, append, delete); sector cache.
- **Done when:** a FAT32 image built on the host with a few files is mounted at `/mnt` and `cat` shows the contents; creating a new file survives a reboot.
- **Pitfalls:** endianness and struct packing; cluster numbers start at 2; writes must update every FAT copy.
- **Alternative:** design your own tiny file system ("LeirFS") for a deeper learning exercise, but keep FAT32 as the interoperable option.

### 7.15 `kernel/ipc/` (M11)
- **Build:** pipe object with a ring buffer and reader/writer wait queues; `pipe()` syscall; `fork`/`exec`/`wait` semantics; simple signals (`SIGKILL`, `SIGINT` from Ctrl+C).
- **Done when:** `echo hello | cat` works in the shell.
- **Pitfalls:** closing write ends so readers see EOF; wakeup races.

### 7.16 `libc/` (M9)
- **Build:** syscall wrappers (`write`, `read`, `open`, `close`, `exit`, `fork`, `exec`, `wait`, `pipe`, `getpid`, `sbrk`/`mmap`); `printf`, `puts`, `putchar`; string functions; `malloc`/`free` on top of `sbrk`; `_start` that calls `main` and then `exit`; `crt0.o`.
- **Done when:** user programs are written like normal C programs without touching syscall numbers directly.

### 7.17 `user/`, programs (M9)
- `init`: starts the shell, respawns it if it exits, reaps orphans.
- `shell`: prompt, line editing, parse, run commands, `|` pipes, `<` `>` redirects, `cd`, `exit`.
- `coreutils`: `ls`, `cat`, `echo`, `mkdir`, `rm`, `ps`, `uptime`, `mem`, `clear`.
- **Done when:** you can navigate the file system and run programs interactively.

---

## 8. Syscall ABI and table

### ABI (follow the Linux x86_64 convention for familiarity)
- Number in `rax`
- Arguments in `rdi, rsi, rdx, r10, r8, r9`
- Return value in `rax` (negative = error code)
- `rcx` and `r11` are destroyed by the CPU
- Instruction: `syscall`

### Initial table (extend in `docs/syscall-table.md`)

| No | Name | Args | Purpose |
|---|---|---|---|
| 0 | `read` | fd, buf, len | Read from file/device |
| 1 | `write` | fd, buf, len | Write to file/device |
| 2 | `open` | path, flags | Open file |
| 3 | `close` | fd | Close file |
| 4 | `exit` | code | Terminate process |
| 5 | `getpid` | - | Process ID |
| 6 | `fork` | - | Duplicate process |
| 7 | `exec` | path, argv | Replace process image |
| 8 | `wait` | pid, status* | Wait for child |
| 9 | `sbrk` | increment | Grow heap |
| 10 | `pipe` | fds[2] | Create pipe |
| 11 | `readdir` | fd, entry* | Read directory |
| 12 | `stat` | path, stat* | File info |
| 13 | `sleep_ms` | ms | Sleep |
| 14 | `kill` | pid, sig | Send signal |

Error codes: define your own small `errno` list (ENOENT, EBADF, EINVAL, ENOMEM, EFAULT...).

---

## 9. Build system

- A single top-level `Makefile` with these targets:
  - `make`: build kernel, libc, user programs, initramfs, ISO
  - `make run`: boot in QEMU
  - `make debug`: boot paused with GDB stub
  - `make test`: run the Go test runner
  - `make iso`, `make disk`, `make clean`
- Auto-generate header dependencies (`-MMD -MP`).
- Output everything under `build/`.
- Keep kernel flags and user flags separate (user programs may use SSE, kernel may not).

### QEMU command reference
```
qemu-system-x86_64 -M q35 -m 256M \
  -cdrom build/leiros.iso \
  -drive file=build/disk.img,format=raw,if=ide \
  -serial stdio -no-reboot -no-shutdown
```
Useful extras:
- `-s -S`: GDB server on port 1234, wait at start
- `-d int,cpu_reset -D build/qemu.log`: log interrupts and resets (great for triple faults)
- `-display none`: headless for tests
- `-device isa-debug-exit,iobase=0xf4,iosize=0x04`: let the kernel exit QEMU with a status code (used by tests)
- `-smp 1`: stay single-core until you choose to do SMP

---

## 10. Go tools (host side)

| Tool | Job | Useful Go packages |
|---|---|---|
| `tools/mkimage` | Build a raw disk image, partition it, format FAT32, copy files; wrap `xorriso`/`limine` for the ISO | `os/exec`, `encoding/binary`, `os`, `flag` |
| `tools/mkinitramfs` | Pack a directory into a ustar tar for the kernel | `archive/tar`, `io/fs`, `path/filepath` |
| `tools/testrunner` | Start QEMU headless with a timeout, capture serial, check for `[PASS]`/`[FAIL]` markers, translate the `isa-debug-exit` code | `os/exec`, `bufio`, `context`, `time` |
| `tools/serialmon` | Connect to QEMU serial over a socket/pty, colour log levels, save logs, grep live | `net`, `bufio`, `regexp` |

Later ideas: a Go tool to parse the kernel's panic dump and resolve `RIP` to function names using `addr2line`, a symbol-table generator, a boot-time profiler.

Testing convention: the kernel prints lines like `[TEST] pmm_alloc ... PASS` and finally `[TESTS DONE] failed=0`, then exits QEMU through the debug-exit device. `testrunner` turns that into a process exit code so CI can use it.

---

## 11. Testing strategy

1. **In-kernel self-tests**: compiled with `CONFIG_SELFTEST=1`, run after init, print PASS/FAIL per test. Cover lib, PMM, VMM, heap, scheduler, VFS.
2. **QEMU integration tests**: Go test runner boots the ISO and checks the serial transcript.
3. **User-space tests**: small programs in `tests/` that exercise syscalls and print results.
4. **Host unit tests**: pure logic (printf formatter, bitmap, tar parser, FAT32 parser) can be compiled for the host and tested with a normal C test harness. This is the fastest feedback loop.
5. **Stress tests**: random alloc/free, many tasks, long-running timer test.
6. **CI**: GitHub Actions running build + `make test` on every push.

---

## 12. Debugging guide

### Triple fault / endless reboot
Run with `-d int,cpu_reset -no-reboot -no-shutdown`. The last interrupt in the log before reset tells you the first fault. Usual causes: bad IDT, bad stack, page fault in the page-fault handler, double fault without IST.

### GDB with QEMU
```
make debug                       # terminal 1
gdb build/kernel.elf             # terminal 2
(gdb) target remote :1234
(gdb) break kmain
(gdb) continue
```
Handy commands: `info registers`, `x/16gx $rsp`, `bt`, `layout asm`, `monitor info registers`, `monitor info mem`, `monitor info tlb`.

### QEMU monitor
`Ctrl+A, C` with `-serial mon:stdio` gives `info registers`, `info mem`, `xp /8x 0x1000` (physical memory dump).

### Habits that save weeks
- Print the faulting `RIP`, `CR2`, error code and a backtrace in every exception.
- Add a `panic()` with file/line.
- Use canaries and poison values (`0xDEADBEEF`) for freed memory in debug builds.
- Add `kassert()` liberally; remove none.
- Commit after every working step so you can bisect.

---

## 13. Roadmap and milestones

| ID | Milestone | Visible result |
|---|---|---|
| M0 | Toolchain and boot | ISO boots in QEMU, `kmain` reached (verified in GDB) |
| M1 | Hello kernel | Text on serial and screen via `kprintf` |
| M2 | CPU tables | GDT/IDT loaded, divide-by-zero gives a readable dump |
| M3 | Timer | Tick counter printed every second |
| M4 | Memory | PMM stats, VMM mapping test, `kmalloc` stress test pass |
| M5 | Keyboard | Typing echoes on screen |
| M6 | Multitasking | Three threads interleave output |
| M7 | User mode | Ring-3 program calls `write` via `syscall` |
| M8 | ELF + initramfs | `/init` loaded from ramdisk and runs |
| M9 | Shell | `ls`, `cat`, `echo` run from a shell |
| M10 | Disk FS | Files on a virtual disk can be read and written |
| M11 | Polish | pipes, `fork/exec/wait`, CI tests green, docs complete |
| S1 | Stretch | APIC/IOAPIC, SMP |
| S2 | Stretch | virtio-net and a tiny TCP/IP stack |
| S3 | Stretch | Framebuffer GUI, mouse |
| S4 | Stretch | Port TinyGo programs / Go runtime |
| S5 | Stretch | Own bootloader |

Rule: do not start a milestone until the previous one has a passing test.

Suggested pace for a part-time learner: 2 to 3 weeks per milestone up to M6, longer for M7 to M10.

---

## 14. Common bugs and how to recognise them

| Symptom | Likely cause |
|---|---|
| Reboots immediately | Triple fault: IDT/GDT/stack/paging bug. Use `-d int,cpu_reset` |
| Works with `-O0`, breaks with `-O2` | Missing `volatile`, memory barrier, or undefined behaviour |
| Random crash after a few seconds | Interrupt handler clobbering registers, stack overflow, missing EOI |
| Page fault at tiny addresses (`0x0 - 0x1000`) | NULL pointer dereference |
| Page fault at `0xFFFF8000...` addresses | Using a physical address as virtual (forgot HHDM offset) |
| Garbage characters in `kprintf` | Wrong varargs handling for 64-bit values |
| Only the first task runs | Timer interrupt not calling the scheduler or no EOI |
| User program crashes immediately | Missing `U` bit on page tables, bad user stack, wrong selector RPL |
| General protection fault on `iretq` | Wrong frame layout or selectors |
| Heap corruption | Off-by-one write, double free, use after free |

---

## 15. Coding rules and workflow

### Rules
- One module = one folder = one README. The README describes purpose, API, files, tests.
- Public API only through `kernel/include/`. No cross-module internals.
- `-Wall -Wextra -Werror`. No warnings tolerated.
- Prefix public functions with the module name: `pmm_alloc_frame`, `vmm_map`, `sched_yield`.
- Fixed-width integer types (`uint64_t`, `size_t`). Never assume `int` size.
- Every function that can fail returns an error code or NULL, and every caller checks.
- Never use floating point in the kernel.
- Comment *why*, not *what*. Link to the manual section when hardware behaviour is non-obvious (for example "Intel SDM Vol. 3A, 6.14").
- All hardware constants (ports, MSR numbers, flags) are named `#define`s, no magic numbers.

### Git workflow
- `main` always boots.
- One feature branch per milestone step, small commits, message format: `module: what changed`.
- Tag each finished milestone (`m0`, `m1`, ...).
- Keep a `docs/devlog.md` where you write what you learned and which bug took the longest.

### Definition of done for any module
1. Header with documented API in `kernel/include/`
2. Implementation with no warnings
3. Self-test that passes in QEMU
4. Module README updated
5. Entry in `docs/devlog.md`

---

## 16. Resources

### 16.1 Start here (read first)
- OSDev Wiki, the central reference: https://wiki.osdev.org
  - Pages: *Required Knowledge*, *Beginner Mistakes*, *Getting Started*, *GCC Cross-Compiler*, *Limine Bare Bones*, *Higher Half Kernel*, *GDT Tutorial*, *Interrupt Descriptor Table*, *Exceptions*, *8259 PIC*, *Programmable Interval Timer*, *Paging*, *Setting Up Paging*, *Memory Map*, *Page Frame Allocation*, *Writing a Memory Manager*, *PS/2 Keyboard*, *Serial Ports*, *Context Switching*, *SYSCALL/SYSRET*, *ELF*, *Tar*, *FAT*, *ATA PIO Mode*
- Limine bootloader and protocol: https://limine-bootloader.org and https://github.com/limine-bootloader/limine (see `PROTOCOL.md`)
- Limine C template (working minimal x86_64 kernel): https://github.com/limine-bootloader/limine-c-template
- Operating System in 1,000 Lines (compact, practical walkthrough): https://operating-system-in-1000-lines.vercel.app

### 16.2 Free books and courses
- *Operating Systems: Three Easy Pieces* (OSTEP): https://pages.cs.wisc.edu/~remzi/OSTEP/
- MIT 6.828 / 6.S081 course pages and the xv6 book (a small Unix-like teaching OS with very readable source): https://pdos.csail.mit.edu/6.828/ and https://github.com/mit-pdos/xv6-public
- *The Little Book About OS Development*: https://littleosbook.github.io
- *Writing an OS in Rust* (blog_os), concepts transfer directly even in C: https://os.phil-opp.com
- Bran's Kernel Development Tutorial: http://www.osdever.net/bkerndev/
- Nanobyte "Building an OS" video series (YouTube), a gentle visual introduction
- *What Every Programmer Should Know About Memory*, Ulrich Drepper (free PDF): useful for caches and paging intuition

### 16.3 Books worth buying or borrowing
- *Operating Systems: Principles and Practice*, Anderson and Dahlin
- *Modern Operating Systems*, Andrew S. Tanenbaum
- *Operating Systems: Design and Implementation* (Minix), Tanenbaum and Woodhull
- *Computer Systems: A Programmer's Perspective* (CS:APP), Bryant and O'Hallaron: linking, memory, processes, signals from the programmer's side
- *Understanding the Linux Kernel*, Bovet and Cesati: how a real kernel organises the same ideas
- *Linux Device Drivers* (free online): driver structure
- *The Linux Programming Interface*, Michael Kerrisk: the syscall semantics you are implementing
- *Modern X86 Assembly Language Programming*: assembly reference

### 16.4 Hardware and ABI references
- Intel 64 and IA-32 Architectures Software Developer's Manual (SDM): https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html
  - Vol. 3A: system programming (paging, interrupts, GDT/IDT, MSRs); the chapters on protected-mode memory management and interrupt handling are your bible
- AMD64 Architecture Programmer's Manual, Vol. 2 (System Programming): https://www.amd.com/en/search/documentation/hub.html
- System V AMD64 ABI: https://gitlab.com/x86-psABIs/x86-64-ABI
- ELF specification (System V gABI) and the *Tool Interface Standard ELF* document
- 16550 UART datasheet
- ACPI specification (for MADT, RSDP, later APIC work): https://uefi.org/specifications
- FAT32: Microsoft "FAT32 File System Specification" (`fatgen103`)
- USTAR tar format: POSIX tar format description

### 16.5 Tools documentation
- QEMU: https://www.qemu.org/docs/master/
- GDB: https://sourceware.org/gdb/documentation/
- NASM: https://www.nasm.us/doc/
- GNU Make: https://www.gnu.org/software/make/manual/
- GNU ld linker scripts: https://sourceware.org/binutils/docs/ld/Scripts.html
- Go documentation and standard library: https://go.dev/doc/ and https://pkg.go.dev/std
- xorriso (ISO creation): https://www.gnu.org/software/xorriso/

### 16.6 Source code worth reading
- xv6 (x86 and RISC-V): the clearest small Unix kernel
- SerenityOS (kernel and LibC in C++): https://github.com/SerenityOS/serenity
- Linux kernel `arch/x86`, `mm/`, `kernel/sched/`: https://github.com/torvalds/linux (read for ideas, not to copy)
- Minix 3: microkernel design
- MOROS, ToaruOS, and other hobby OSs with good structure

### 16.7 Go and OS research (for the Go side and stretch goals)
- TinyGo (Go on bare metal and microcontrollers): https://tinygo.org
- MIT Biscuit: *The benefits and costs of writing a POSIX kernel in a high-level language* (OSDI 2018): https://pdos.csail.mit.edu/papers/biscuit.pdf
- gopher-os (hobby Go kernel): https://github.com/achilleasa/gopher-os
- Go runtime internals: *A Quick Guide to Go's Assembler* and `runtime` package source

### 16.8 Communities
- OSDev Forum: https://forum.osdev.org
- OSDev Discord and the `r/osdev` subreddit
- Stack Overflow tags `osdev` and `x86-64`

### 16.9 Suggested reading order
1. OSDev *Required Knowledge* and *Beginner Mistakes*
2. Limine C template, get it booting (M0)
3. OSTEP chapters on virtualisation: processes, scheduling, address spaces, paging
4. Intel SDM Vol. 3A chapters on interrupts and paging while doing M2 to M4
5. xv6 book chapters as you reach scheduling (M6), syscalls (M7), file systems (M8 to M10)
6. CS:APP linking and processes chapters for the ELF loader and `fork/exec`

---

## 17. Glossary

- **GDT / IDT / TSS**: tables and structures that define segments, interrupt handlers and the kernel stack for ring changes
- **Ring 0 / Ring 3**: kernel privilege / user privilege
- **HHDM**: Higher Half Direct Map, all physical RAM mapped at a fixed virtual offset
- **PMM / VMM**: physical / virtual memory manager
- **PML4**: top-level page table in 4-level paging
- **TLB**: cache of address translations, flushed with `invlpg` or by reloading `CR3`
- **IRQ / EOI**: hardware interrupt request / end-of-interrupt acknowledgement
- **PCB**: process control block (the kernel's record of a process)
- **VFS**: virtual file system, a common interface above different file systems
- **initramfs**: archive loaded at boot and used as the first (RAM) file system
- **ELF**: executable file format for programs
- **MSR**: model-specific register, accessed with `rdmsr`/`wrmsr`
- **Triple fault**: unrecoverable CPU fault chain that resets the machine

---

## License
MIT (or your choice). Add a `LICENSE` file at the root.