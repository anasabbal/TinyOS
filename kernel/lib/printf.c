/* IMPLEMENTATION GUIDE — printf.c
 * Goal: implement deterministic kernel formatting for kprintf/klog without hosted libc.
 * Parse flags, width, length modifiers and the supported conversions in README: %d, %u,
 * %x, %p, %s, %c, %lu, %llx and %%; define behavior for unknown specifiers and NULL
 * strings. Use va_list correctly and unsigned arithmetic for minimum signed values. Do
 * not allocate; format incrementally to a console sink. Avoid recursive logging if the
 * console reports failure. Keep the exact subset documented and test width/zero-padding,
 * pointer width, negative values, zero, long-long and truncated strings. Separate format
 * parsing from backend output enough to test with a buffer sink on the host if possible.
 */
