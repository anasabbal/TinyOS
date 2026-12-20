; IMPLEMENTATION GUIDE — boot/entry.asm
; Goal: establish the small, known machine state needed to enter C kernel startup.
; Confirm the Limine entry contract and document which registers contain boot context;
; do not use assumptions copied from a different boot protocol. Export the exact entry
; symbol consumed by linker.ld. Reserve/use a kernel boot stack with correct alignment,
; clear DF, preserve any required bootloader handoff pointer, and call kernel_main using
; the System V AMD64 ABI. If C returns, disable interrupts and halt in a loop. The early
; path must not use a stack protector, libc, global constructors, or uninitialized heap.
; Keep assembly short and annotate register inputs, outputs, clobbers and stack changes.
