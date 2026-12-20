# kernel

Describe the purpose and planned contents of `kernel/` here.
## Detailed implementation plan

Kernel code is freestanding GNU C plus a small amount of NASM. Build layers in dependency order: low-level architecture and logging, memory, drivers, scheduling, VFS/syscalls, loader and user startup. Public cross-module contracts live in kernel/include; module-private details stay local. Keep interrupt paths bounded and never trust user pointers.
