/* IMPLEMENTATION GUIDE — cpu.c
 * Goal: centralize small CPU feature and register helpers that do not belong to GDT/IDT
 * or MSR policy. Define named bit constants and typed wrappers for reading CR0/CR2/CR3/
 * CR4, writing only allowed control bits, invalidating a page (invlpg), halting, pause,
 * and interrupt flag inspection if not placed elsewhere. Check CPUID features before
 * enabling NX, syscall, APIC, or other optional capabilities; report unsupported required
 * features cleanly. Keep privileged assembly in short inline functions with constraints,
 * and document preconditions (ring 0, interrupts state, canonical addresses). Coordinate
 * ownership: VMM owns paging decisions, msr.c owns MSRs, io.c owns port I/O. Avoid broad
 * policy functions that initialize several unrelated subsystems. Add compile-time type
 * safety and a small boot-time feature report for serial diagnostics.
 */
