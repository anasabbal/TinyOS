/* IMPLEMENTATION GUIDE — bitmap.c
 * Goal: implement allocation-free bitmap operations for PMM and other modules. Define
 * bit numbering within bytes, caller-provided storage size, whether unused tail bits are
 * treated allocated, and return values for invalid indices. Provide init/fill, get, set,
 * clear, find-first-zero and optionally range operations. Search must not read beyond the
 * supplied bit count; avoid compiler builtins unavailable in the freestanding target or
 * provide a portable fallback. This low-level utility should not take a lock itself.
 * Test zero/full maps, first/last bits, non-byte-aligned lengths and out-of-range access.
 */
