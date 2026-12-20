/* IMPLEMENTATION GUIDE — isr.c
 * Goal: interpret the normalized interrupt frame created by isr_stubs.asm and route it
 * to exception diagnostics or registered IRQ handlers. Define a C frame structure with
 * exact field order and fixed-width types; assert offsets if assembly shares constants.
 * For exceptions, print vector, error code, RIP/CS/RFLAGS, general registers and CR2 for
 * page faults. Decode page-fault present/write/user/reserved/instruction bits. Fatal
 * kernel exceptions should panic; user faults should terminate that task once process
 * handling exists. For external IRQs, call only short non-blocking handlers, then issue
 * the correct PIC/APIC EOI exactly once. Handle spurious IRQs and unexpected vectors.
 * Do not allocate, sleep, or run printf-heavy paths in ordinary IRQ handlers.
 */
