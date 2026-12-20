/* IMPLEMENTATION GUIDE — heap.c
 * Goal: provide kernel kmalloc/kfree using virtual pages obtained from PMM/VMM. Begin
 * with a bump allocator only if its limitations are clearly scoped; then use block
 * metadata for free-list allocation, splitting and coalescing. Guarantee at least 16-byte
 * alignment, detect size overflow, zero or poison memory according to debug policy, and
 * define behavior for zero-size and invalid/double free. Grow heap by mapping pages at the
 * documented heap region, never overlap HHDM, image or stack regions, and consider guard
 * pages. Heap APIs are generally not IRQ-safe; state that in headers and avoid allocation
 * in interrupt handlers. Test varied allocation sizes, alignment, exhaustion and reuse.
 */
