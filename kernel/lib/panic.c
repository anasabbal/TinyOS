/* IMPLEMENTATION GUIDE — panic.c
 * Goal: stop safely when a kernel invariant makes continued execution unsafe. Provide
 * panic(message, file, line) and kassert(condition) macros that preserve source context.
 * Print a clear prefix and useful CPU/interrupt context through a panic-safe serial
 * routine, then disable interrupts and halt forever. Avoid heap, locks that could already
 * be held, scheduler calls and recursive printf paths. Assertions must remain enabled in
 * all builds per coding-style policy. Invalid user input and ordinary device errors must
 * return errors instead of invoking panic. Consider a debug-exit signal for test builds.
 */
