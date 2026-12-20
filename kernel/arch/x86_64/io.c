/* IMPLEMENTATION GUIDE — io.c
 * Goal: provide the only low-level x86 port I/O primitives used by drivers. Implement
 * inb/inw/inl and outb/outw/outl with fixed-width inputs/outputs, volatile inline asm,
 * correct accumulator and DX constraints, and a memory clobber where ordering with
 * memory-mapped/device state matters. Optionally add an explicit I/O wait helper only
 * if required by the chosen hardware. Keep port constants in the owning driver, not as
 * magic values here. Document that port I/O is privileged and that calls can stall.
 * No driver protocol or register sequencing belongs in this file. Compile with the
 * selected cross compiler and inspect warnings for narrowing conversions.
 */
