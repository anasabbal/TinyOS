/* IMPLEMENTATION GUIDE — timer.c
 * Goal: provide periodic interrupts and monotonic time for scheduler and sleep APIs.
 * First select and document PIC/PIT setup: remap PIC vectors away from CPU exceptions,
 * mask unused lines, program PIT divisor for a stated frequency, unmask IRQ0, and send
 * EOI. Keep the interrupt handler to tick increment and a bounded scheduler request.
 * Use a 64-bit tick counter with safe reads on the target architecture; convert ticks to
 * milliseconds without overflow. Define whether sleep busy-waits initially and later
 * blocks through scheduler queues. Do not print each tick. Test repeated interrupts, EOI,
 * approximate uptime and one-second cadence under QEMU.
 */
