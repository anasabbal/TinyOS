<!-- Learning resource catalogue: group authoritative references by topic and milestone; verify links and distinguish required reading from optional background. -->

# Resources

Everything worth reading while building TinyOS, grouped by topic. Links come from memory, so verify them if one is broken and search the title instead.

---

## 1. Start here

| Resource | Link | Why |
|---|---|---|
| OSDev Wiki | https://wiki.osdev.org | The main hobby-OS reference |
| Limine bootloader | https://limine-bootloader.org | Boot protocol and configuration |
| Limine repository and `PROTOCOL.md` | https://github.com/limine-bootloader/limine | Exact request/response structures |
| Limine C template | https://github.com/limine-bootloader/limine-c-template | Minimal working x86_64 kernel |
| Operating System in 1,000 Lines | https://operating-system-in-1000-lines.vercel.app | Short, practical walkthrough |

### OSDev pages to read (search the title)
- Required Knowledge, Beginner Mistakes, Getting Started
- GCC Cross-Compiler
- Limine Bare Bones
- Higher Half Kernel
- GDT Tutorial, Global Descriptor Table
- Interrupt Descriptor Table, Interrupts, Exceptions
- 8259 PIC, Programmable Interval Timer
- Paging, Setting Up Paging, Page Tables
- Memory Map, Page Frame Allocation, Writing a Memory Manager
- Serial Ports, PS/2 Keyboard
- Context Switching, Scheduling Algorithms
- SYSCALL/SYSRET, System Calls
- ELF, Executable and Linkable Format
- Tar, FAT, ATA PIO Mode

---

## 2. Free books and courses

| Resource | Link | Use it for |
|---|---|---|
| Operating Systems: Three Easy Pieces (OSTEP) | https://pages.cs.wisc.edu/~remzi/OSTEP/ | Theory: processes, scheduling, paging, files |
| MIT 6.828 / 6.S081 | https://pdos.csail.mit.edu/6.828/ | Course material and labs |
| xv6 source (x86) | https://github.com/mit-pdos/xv6-public | Readable small Unix kernel |
| The Little Book About OS Development | https://littleosbook.github.io | Step-by-step introduction |
| Writing an OS in Rust (blog_os) | https://os.phil-opp.com | Excellent explanations, concepts apply to C |
| Bran's Kernel Development Tutorial | http://www.osdever.net/bkerndev/ | Classic simple tutorial (32-bit) |
| What Every Programmer Should Know About Memory | search the title (Ulrich Drepper) | Caches and memory behaviour |
| Nanobyte "Building an OS" series | YouTube | Visual introduction |

---

## 3. Books

- *Operating Systems: Principles and Practice*, Anderson and Dahlin
- *Modern Operating Systems*, Andrew S. Tanenbaum
- *Operating Systems: Design and Implementation* (Minix), Tanenbaum and Woodhull
- *Computer Systems: A Programmer's Perspective* (CS:APP), Bryant and O'Hallaron: linking, processes, memory, signals
- *Understanding the Linux Kernel*, Bovet and Cesati
- *The Linux Programming Interface*, Michael Kerrisk: exact semantics of the syscalls you implement
- *Linux Device Drivers* (free online): driver structure
- *The C Programming Language*, Kernighan and Ritchie
- *Expert C Programming: Deep C Secrets*, Peter van der Linden

---

## 4. Hardware and ABI references

| Document | Where | Needed for |
|---|---|---|
| Intel SDM (Software Developer's Manual) | https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html | Everything CPU related |
| AMD64 Architecture Programmer's Manual, Vol. 2 | https://www.amd.com/en/search/documentation/hub.html | System programming, `syscall` details |
| System V AMD64 ABI | https://gitlab.com/x86-psABIs/x86-64-ABI | Calling convention, stack alignment |
| ELF specification (gABI) | search "System V gABI ELF" | Loader |
| ACPI specification | https://uefi.org/specifications | RSDP, MADT, APIC setup |
| 16550 UART datasheet | search the title | Serial driver |
| FAT32 specification (`fatgen103`) | search the title | FAT32 driver |
| POSIX ustar format | search "ustar tar format" | initramfs |
| PS/2 controller documentation | OSDev "8042 PS/2 Controller" | Keyboard |

### Most important SDM chapters (Vol. 3A)
- Protected-mode memory management (segments, paging)
- Interrupt and exception handling
- Task management (TSS)
- System architecture overview, control registers, MSRs
- Model-specific registers for `EFER`, `STAR`, `LSTAR`, `SFMASK`

---

## 5. Tool documentation

| Tool | Link |
|---|---|
| QEMU | https://www.qemu.org/docs/master/ |
| GDB | https://sourceware.org/gdb/documentation/ |
| NASM | https://www.nasm.us/doc/ |
| GNU Make | https://www.gnu.org/software/make/manual/ |
| GNU ld linker scripts | https://sourceware.org/binutils/docs/ld/Scripts.html |
| GCC options | https://gcc.gnu.org/onlinedocs/gcc/Option-Summary.html |
| xorriso | https://www.gnu.org/software/xorriso/ |
| Go documentation | https://go.dev/doc/ |
| Go standard library | https://pkg.go.dev/std |

### Go packages for the host tools
- `os/exec`, `context`, `time`: run QEMU with timeouts
- `bufio`, `regexp`: parse serial output
- `archive/tar`: build the initramfs
- `encoding/binary`: write disk structures (MBR, FAT32)
- `flag`: command-line options
- `net`: connect to QEMU serial sockets

---

## 6. Source code worth reading

| Project | Link | What to learn |
|---|---|---|
| xv6 | https://github.com/mit-pdos/xv6-public | Compact Unix design |
| SerenityOS | https://github.com/SerenityOS/serenity | Large, clean modern OS |
| Linux kernel | https://github.com/torvalds/linux | `arch/x86`, `mm/`, `kernel/sched/` for ideas |
| Minix 3 | https://github.com/Stichting-MINIX-Research-Foundation/minix | Microkernel design |
| ToaruOS | https://github.com/klange/toaru-rewrite | Hobby OS with many features |

Read to understand ideas. Do not copy code; write your own so you learn it.

---

## 7. Go-specific and research material

| Resource | Link | Topic |
|---|---|---|
| TinyGo | https://tinygo.org | Go on bare metal |
| Biscuit paper (MIT) | https://pdos.csail.mit.edu/papers/biscuit.pdf | Kernel in a high-level language |
| gopher-os | https://github.com/achilleasa/gopher-os | Hobby kernel in Go |
| Go runtime source | https://github.com/golang/go/tree/master/src/runtime | What a Go runtime needs from an OS |

---

## 8. Communities

- OSDev Forum: https://forum.osdev.org
- OSDev Discord
- `r/osdev` subreddit
- Stack Overflow tags: `osdev`, `x86-64`, `assembly`

When asking for help, include: what you expected, what happened, the QEMU command, `-d int,cpu_reset` log output, and the smallest code that reproduces it.

---

## 9. Reading plan by milestone

| Milestone | Read before or while coding |
|---|---|
| M0 | OSDev Required Knowledge, Limine template, GCC Cross-Compiler |
| M1 | Serial Ports, Limine framebuffer, C varargs (K&R) |
| M2 | OSDev GDT/IDT/Exceptions, Intel SDM Vol. 3A interrupts chapter |
| M3 | OSDev PIC and PIT pages |
| M4 | OSTEP address spaces and paging chapters, SDM paging chapter, OSDev memory pages |
| M5 | OSDev PS/2 Keyboard |
| M6 | OSTEP scheduling chapters, OSDev Context Switching, xv6 `swtch` and scheduler |
| M7 | OSDev SYSCALL/SYSRET, AMD64 manual `syscall` section, TSS section |
| M8 | ELF specification, OSDev ELF and Tar, xv6 `exec` |
| M9 | CS:APP linking and processes, K&R, Kerrisk |
| M10 | OSTEP file system chapters, FAT32 specification, OSDev ATA PIO |
| M11 | OSTEP concurrency chapters, xv6 pipes |

---

## 10. Personal reading log

Keep notes here as you go.

| Date | Resource | Key takeaway |
|---|---|---|
|  |  |  |