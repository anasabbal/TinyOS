<!-- Architecture reference: document boot flow, subsystem boundaries, dependency direction, address-space model, and interfaces between kernel layers. Update when architecture decisions change. -->

# Architecture

This document explains how TinyOS is structured, how the parts talk to each other, and why the main design choices were made.

---

## 1. Design summary

| Decision | Choice | Reason |
|---|---|---|
| CPU architecture | x86_64, long mode | Most documentation and tooling |
| Kernel model | Monolithic | Simplest to build and debug while learning |
| Kernel language | C11 (freestanding) + NASM | No runtime needed |
| Host tools | Go | Fast to write, good standard library |
| Bootloader | Limine | Gives 64-bit mode, memory map, framebuffer, modules |
| Memory | 4-level paging, 4 KiB pages, higher-half kernel | Standard modern layout |
| Scheduling | Preemptive round-robin | Simple and fair |
| Cores | Single core | SMP is a stretch goal |
| Testing environment | QEMU (q35) | Reproducible, scriptable, GDB support |

---

## 2. Layer diagram

```
+---------------------------------------------------------------+
|                     USER SPACE (ring 3)                       |
|   shell      init      ls cat echo ...      libc              |
+------------------------------+--------------------------------+
                               |  syscall / sysret
+------------------------------v--------------------------------+
|                     KERNEL SPACE (ring 0)                     |
|                                                               |
|  syscall dispatch  |  scheduler + processes  |  IPC (pipes)   |
|  VFS -> initramfs, FAT32, devfs                               |
|  memory manager: PMM -> VMM -> kernel heap                    |
|  drivers: serial, console, timer, keyboard, disk              |
|  CPU: GDT, TSS, IDT, exceptions, IRQs                         |
+------------------------------+--------------------------------+
|                 Limine bootloader (BIOS/UEFI)                 |
+------------------------------+--------------------------------+
|                    CPU, RAM, devices (QEMU)                   |
+---------------------------------------------------------------+
```

---

## 3. Boot sequence

1. Firmware (BIOS or UEFI) loads Limine.
2. Limine reads its configuration, loads the kernel ELF and the initramfs module.
3. Limine switches the CPU to long mode, sets up paging (higher-half kernel plus a direct map of physical RAM), and jumps to the kernel entry.
4. The kernel entry calls `kmain()`.
5. `kmain()` initialises, in this order:
   1. Serial and console (so logging works)
   2. GDT, TSS
   3. IDT, exception handlers
   4. Physical memory manager (PMM)
   5. Virtual memory manager (VMM)
   6. Kernel heap
   7. Timer (PIT) and interrupts enabled
   8. Keyboard
   9. Scheduler and first tasks
   10. VFS, initramfs mounted
   11. Syscall interface
   12. Load and start `/init`
6. `/init` starts the shell.

Rule: each step logs one line to serial when it finishes, so a hang always shows where it stopped.

---

## 4. Modules and responsibilities

| Module | Folder | Owns | Must NOT |
|---|---|---|---|
| Boot | `boot/` | Bootloader config, early entry | Contain kernel logic |
| Kernel lib | `kernel/lib/` | `kprintf`, string/memory functions, panic, data structures | Depend on drivers |
| CPU/arch | `kernel/arch/x86_64/` | GDT, TSS, IDT, ISR stubs, port I/O, MSRs | Know about processes or files |
| PMM | `kernel/mm/pmm/` | Physical frames | Touch page tables |
| VMM | `kernel/mm/vmm/` | Page tables, address spaces | Decide what memory is used for |
| Heap | `kernel/mm/heap/` | `kmalloc`/`kfree` | Talk to hardware |
| Serial/console | `kernel/drivers/serial`, `console` | Text output | Parse input |
| Timer | `kernel/drivers/timer/` | Ticks, uptime | Schedule tasks (it only calls a hook) |
| Keyboard | `kernel/drivers/keyboard/` | Scancodes to characters | Run a shell |
| Disk | `kernel/drivers/disk/` | Block read/write | Know file systems |
| Scheduler | `kernel/sched/` | Tasks, context switch, run queue | Know file formats |
| Syscalls | `kernel/syscall/` | Entry, dispatch, argument validation | Implement the work itself |
| Loader | `kernel/loader/` | ELF parsing and process image setup | Own the file system |
| VFS | `kernel/fs/vfs/` | Paths, file descriptors, mounts | Know disk layouts |
| initramfs | `kernel/fs/initramfs/` | Read-only tar archive in RAM | Write files |
| FAT32 | `kernel/fs/fat32/` | FAT32 layout | Talk to hardware directly |
| IPC | `kernel/ipc/` | Pipes, signals | Own scheduling |
| libc | `libc/` | Syscall wrappers, standard functions | Run in ring 0 |
| User programs | `user/` | init, shell, utilities | Call the kernel except via libc |

---

## 5. Dependency rules

```
user programs -> libc -> (syscall) -> kernel/syscall
kernel/syscall -> sched, fs/vfs, ipc, mm
fs/vfs -> fs/initramfs, fs/fat32, devfs
fs/fat32 -> drivers/disk
sched -> mm, arch, timer (hook)
mm/heap -> mm/vmm -> mm/pmm
everything -> kernel/lib, kernel/include
```

Rules:
- Upper layers call lower layers, never the reverse. The only exception is registered callbacks (for example the timer calling the scheduler through a hook).
- Modules communicate only through headers in `kernel/include/`.
- Drivers register themselves with a subsystem (console, VFS, block layer). Subsystems never include driver headers.
- No circular dependencies. If two modules need each other, extract a third interface.

---

## 6. Key mechanisms

### 6.1 Interrupt handling
1. CPU looks up the vector in the IDT.
2. An assembly stub pushes a dummy error code if needed, then the vector number.
3. A common stub saves all general-purpose registers and builds an interrupt frame.
4. It calls a C handler with a pointer to the frame.
5. For IRQs the handler sends an EOI to the interrupt controller.
6. Registers are restored and `iretq` returns.

### 6.2 Context switch
- Each task has its own kernel stack.
- Switching saves the callee-saved registers (`rbx`, `rbp`, `r12`-`r15`) and the stack pointer of the old task, then loads those of the new task.
- A new task's stack is prepared so that the first switch "returns" into its entry function.
- The TSS `rsp0` field is updated so ring-3 to ring-0 transitions use the right kernel stack.

### 6.3 System calls
1. User code puts the number in `rax`, arguments in `rdi, rsi, rdx, r10, r8, r9` and runs `syscall`.
2. The CPU jumps to the address in `LSTAR`.
3. The entry stub switches to the kernel stack and saves user state.
4. The dispatcher validates arguments and calls the handler.
5. The result is returned in `rax`, and `sysretq` returns to user mode.

### 6.4 Memory
- PMM hands out physical 4 KiB frames.
- VMM maps frames into address spaces.
- Heap builds on VMM to serve `kmalloc`.
- Each process has its own PML4. The kernel half is shared across all of them.
- See `memory-map.md` for exact addresses.

### 6.5 Files
- Processes use file descriptors (small integers).
- The fd table points to open-file objects, which point to VFS nodes.
- The VFS calls the file system driver's operations table (`read`, `write`, `readdir`, ...).
- Devices appear as files under `/dev`.

---

## 7. Error handling policy

- Kernel functions return `0` or a positive value on success and a negative error code on failure, or `NULL` for pointers.
- Callers always check return values.
- Unrecoverable kernel errors call `panic()`, which prints the message, file and line, registers and a backtrace, then halts.
- A fault caused by a user program kills that process. A fault caused by the kernel is a panic.

---

## 8. Concurrency policy (single core)

- Interrupts can preempt kernel code at any time.
- Shared data touched by both normal code and interrupt handlers is protected by disabling interrupts briefly or by a spinlock.
- Never hold a lock across a context switch.
- Keep interrupt handlers short and do not allocate memory inside them.

---

## 9. Logging

- All logging goes through `kprintf` to serial first, framebuffer second.
- Levels: `[INFO]`, `[WARN]`, `[ERR ]`, `[TEST]`, `[PANIC]`.
- Every module prints one line when it finishes initialising.

---

## 10. Future design options

- Microkernel version (drivers as user processes)
- APIC/IOAPIC and SMP
- Copy-on-write `fork`
- Demand paging and swap
- Networking stack (virtio-net)
- Running TinyGo or Go programs in user space

Record any decision that changes this document in `docs/devlog.md` with the date and reason.