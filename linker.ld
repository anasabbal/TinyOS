/* IMPLEMENTATION GUIDE — linker.ld
 * Goal: produce a higher-half ELF kernel whose entry, boot requests and section layout
 * match Limine and the x86_64 code model. Start with ENTRY(kernel_entry) and PHDRS for
 * executable, read-only and writable load segments. Set the virtual base to the chosen
 * higher-half address (README currently proposes 0xFFFFFFFF80000000); derive physical
 * load addresses in the way the selected Limine protocol expects rather than assuming
 * VMA equals LMA. Place .text, .rodata, .data and .bss on 4 KiB boundaries and assign
 * correct ELF flags: text RX, rodata R, data/bss RW and never W+X. Keep request marker
 * sections in the output ELF and export start/end symbols used by memory reservation or
 * diagnostics. Collect common .rodata.*, .data.*, .bss.*, COMMON and constructor data
 * only if needed. Discard debug metadata from load segments but retain useful symbols
 * in the ELF for GDB. Add ASSERTs for entry/section alignment and image limits. Inspect
 * the program headers with readelf and verify the bootloader loads the image as mapped.
 */
