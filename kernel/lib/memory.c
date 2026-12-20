/* IMPLEMENTATION GUIDE — memory.c
 * Goal: provide compiler-required freestanding byte operations without libc. Implement
 * memcpy for non-overlapping ranges, memmove with overlap-aware direction, memset using
 * unsigned-byte stores, and memcmp with unsigned-byte lexicographic comparison returning
 * negative/zero/positive. Use size_t and avoid alignment assumptions unless a proven fast
 * path is added. Compiler optimization can recognize these functions and emit calls back
 * into them; compile this file with suitable flags or inspect generated assembly to avoid
 * accidental recursion. These routines may run before logging/heap exists. Test zero size,
 * unaligned buffers, overlapping moves and all byte values.
 */
