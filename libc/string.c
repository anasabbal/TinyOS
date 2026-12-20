/* IMPLEMENTATION GUIDE — libc/string.c
 * Goal: implement the user-facing string and memory functions declared by TinyOS libc
 * headers. Keep semantics compatible with standard C for the chosen subset: lengths,
 * comparisons, copy termination, overlap rules and return values. Avoid kernel headers
 * and kernel-only allocation. Since compiler optimizations may replace loops with calls
 * to familiar symbols, inspect freestanding builds for recursion. Add deterministic unit
 * tests for empty, boundary, overlapping and high-bit-byte cases.
 */
