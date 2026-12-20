<!-- Milestone plan: define ordered TinyOS milestones, goals, dependencies, and completion criteria. Keep status and scope consistent with the root README. -->

# Roadmap

The path from an empty folder to a working shell. Each milestone has one visible result. **Do not start a milestone until the previous one passes its test.**

Status legend: `[ ]` not started, `[~]` in progress, `[x]` done.

---

## Overview

| ID | Milestone | Visible result | Status |
|---|---|---|---|
| M0 | Toolchain and boot | ISO boots in QEMU, `kmain` reached | [ ] |
| M1 | Hello kernel | Text on serial and screen | [ ] |
| M2 | CPU tables | Readable exception dump | [ ] |
| M3 | Timer | Tick counter every second | [ ] |
| M4 | Memory | PMM, VMM, heap tests pass | [ ] |
| M5 | Keyboard | Typing echoes on screen | [ ] |
| M6 | Multitasking | Three threads interleave | [ ] |
| M7 | User mode | Ring-3 program uses `write` | [ ] |
| M8 | ELF and initramfs | `/init` loads and runs | [ ] |
| M9 | Shell | Run `ls`, `cat`, `echo` | [ ] |
| M10 | Disk file system | Read/write files on a disk image | [ ] |
| M11 | Polish | Pipes, fork/exec/wait, CI green | [ ] |

Suggested pace for a part-time learner: 2 to 3 weeks per milestone up to M6, longer for M7 to M10.

---

## M0: Toolchain and boot

**Goal:** a kernel that Limine can boot.

Tasks:
- [ ] Install NASM, QEMU, xorriso, GDB, Go
- [ ] Build or install the `x86_64-elf` cross-compiler
- [ ] Get the Limine C template booting
- [ ] Create `linker.ld`, `limine.conf`, `Makefile`
- [ ] Create the repository structure and a README in every folder
- [ ] `make run` boots the ISO in QEMU
- [ ] Attach GDB and break on `kmain`

Test: GDB stops at `kmain`.
Read: OSDev *Required Knowledge*, *Beginner Mistakes*, *Limine Bare Bones*.

---

## M1: Hello kernel

**Goal:** the kernel can print.

Tasks:
- [ ] Serial driver (COM1)
- [ ] Framebuffer console with a bitmap font
- [ ] `kernel/lib`: `memcpy`, `memset`, `memmove`, `memcmp`, `strlen`, `strcmp`
- [ ] `kprintf` with `%d %u %x %p %s %c %lu %llx %%`
- [ ] `panic()` and `assert`

Test: "Hello from TinyOS" appears on serial and screen; printf self-test passes.

---

## M2: CPU tables

**Goal:** the kernel owns the CPU setup and survives faults.

Tasks:
- [ ] GDT with kernel and user segments, TSS
- [ ] IDT with 256 entries
- [ ] ISR stubs for exceptions 0 to 31
- [ ] Exception handler printing vector, error code, RIP, CR2 and registers
- [ ] IST stack for double fault

Test: deliberately trigger divide-by-zero, NULL dereference and `int3`; each prints a readable dump and does not reboot.

---

## M3: Timer and interrupts

**Goal:** a heartbeat.

Tasks:
- [ ] Remap and mask the 8259 PIC
- [ ] IRQ stubs for vectors 32 to 47
- [ ] PIT driver at 100 Hz (or 1000 Hz)
- [ ] Tick counter, `uptime_ms()`
- [ ] Enable interrupts safely

Test: a line prints every second and matches a real stopwatch.

---

## M4: Memory management

**Goal:** the kernel can allocate memory.

Tasks:
- [ ] Parse the Limine memory map
- [ ] PMM bitmap allocator with statistics
- [ ] VMM: map, unmap, translate, new address space
- [ ] Page fault handler with a clear report
- [ ] Kernel heap: bump, then free-list with coalescing
- [ ] Self-tests with stress loops

Test: allocate and free 1000 frames, stats return to start; random `kmalloc`/`kfree` stress passes; touching unmapped memory gives a clear fault report.

---

## M5: Keyboard

**Goal:** input.

Tasks:
- [ ] PS/2 IRQ 1 handler
- [ ] Scancode set 1 to keycode to ASCII (US layout)
- [ ] Shift, Ctrl, Caps Lock, Backspace, Enter
- [ ] Input ring buffer and blocking `kbd_getchar()`

Test: typed text echoes correctly including capital letters and symbols.

---

## M6: Multitasking

**Goal:** many things at once.

Tasks:
- [ ] Task structure and per-task kernel stack
- [ ] Assembly context switch
- [ ] Round-robin scheduler driven by the timer
- [ ] Idle task
- [ ] `yield`, `sleep`, block and wake
- [ ] Update TSS `rsp0` on switch

Test: three threads printing different letters interleave for 10 minutes without a crash.

---

## M7: User mode and syscalls

**Goal:** run unprivileged code.

Tasks:
- [ ] `syscall`/`sysret` setup (EFER, STAR, LSTAR, SFMASK)
- [ ] Syscall entry stub and dispatcher
- [ ] `copy_from_user` / `copy_to_user`
- [ ] Syscalls: `write`, `exit`, `getpid`
- [ ] Enter ring 3 with a user stack
- [ ] Kill a process that faults in user mode

Test: a tiny embedded user program prints through `write`; one that touches kernel memory is killed and the kernel continues.

---

## M8: ELF loader and initramfs

**Goal:** run real programs from files.

Tasks:
- [ ] Limine module for the initramfs
- [ ] Go tool `mkinitramfs` (tar packer)
- [ ] Tar reader (initramfs driver)
- [ ] VFS: nodes, paths, fd table, `open/read/close`
- [ ] devfs: `/dev/console`, `/dev/null`
- [ ] ELF64 loader (`PT_LOAD`, `.bss`, user stack with argv)
- [ ] Start `/init`

Test: `/init` is loaded from the ramdisk and prints a message from user mode.

---

## M9: libc and shell

**Goal:** interactive use.

Tasks:
- [ ] libc: syscall wrappers, `printf`, string functions, `malloc` over `sbrk`, `crt0`
- [ ] `init` that starts and respawns the shell
- [ ] Shell: prompt, line editing, run programs, `cd`, `exit`
- [ ] Utilities: `ls`, `cat`, `echo`, `clear`, `ps`, `mem`, `uptime`
- [ ] Syscalls: `fork`, `exec`, `wait`, `sbrk`, `readdir`, `stat`

Test: from the shell, list files, read a file and run a program.

---

## M10: Disk file system

**Goal:** persistent storage.

Tasks:
- [ ] Block device interface
- [ ] ATA PIO driver
- [ ] Go tool `mkimage` for disk images
- [ ] MBR partition parsing
- [ ] FAT32 read, then write (create, append, delete, mkdir)
- [ ] Sector cache
- [ ] Mount at `/mnt`

Test: files on a host-built FAT32 image are readable; a file created in TinyOS survives a reboot and opens on the host.

---

## M11: Polish and completeness

**Goal:** a project you can show.

Tasks:
- [ ] Pipes and `dup`/`dup2`
- [ ] Shell pipes and redirects (`|`, `<`, `>`)
- [ ] Basic signals (Ctrl+C)
- [ ] Go test runner and CI pipeline
- [ ] Complete every folder README
- [ ] Demo recording or screenshots in the repo
- [ ] Tag release `v0.1`

Test: `echo hello | cat` prints `hello`; `make test` passes in CI.

---

## Stretch goals

| ID | Goal | Notes |
|---|---|---|
| S1 | APIC, IOAPIC, SMP | Needs ACPI MADT parsing and locks everywhere |
| S2 | virtio-net and a small TCP/IP stack | ARP, IP, UDP first |
| S3 | Framebuffer GUI and mouse | Window drawing, event queue |
| S4 | Run TinyGo or Go programs | Port runtime to the syscall ABI |
| S5 | Own bootloader | 16-bit real mode to long mode |
| S6 | Copy-on-write fork, demand paging | Improves `fork` performance |
| S7 | Own file system | Journaling or log-structured design |
| S8 | Microkernel rewrite | Drivers as user processes |
| S9 | Sound, USB | Large projects each |

---

## Weekly routine suggestion

1. Read the relevant resources first (2 to 3 hours).
2. Write the smallest working version (one evening).
3. Add self-tests (one evening).
4. Refactor and document the module README.
5. Write a short entry in `docs/devlog.md`: what worked, which bug took longest.
6. Tag or commit the finished step.

---

## Definition of done (every milestone)

- Builds with no warnings
- Boots and passes its test in QEMU
- Self-tests included and passing
- Module README updated
- Documentation in `docs/` updated if a decision changed
- Committed with a clear message