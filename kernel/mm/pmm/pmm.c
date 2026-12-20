/* IMPLEMENTATION GUIDE — pmm.c
 * Goal: allocate and release physical 4 KiB frames using only usable memory-map ranges.
 * Choose bitmap or free stack and document indexing: frame number = physical / 4096.
 * Initially mark all frames unavailable, then mark only aligned usable ranges free; also
 * reserve frame zero, kernel image, bootloader-reclaimable data until released, bitmap
 * storage, modules and MMIO/reserved regions. Provide pmm_init(map), pmm_alloc_frame,
 * pmm_free_frame, optional contiguous allocation and total/used/free statistics. Define
 * failure values unambiguously and return physical addresses, not HHDM virtual pointers.
 * Check map arithmetic and highest-address bitmap sizing for overflow. Reject unaligned,
 * out-of-range, reserved and double frees. Use a lock only after SMP/concurrency requires
 * it, but define interrupt safety. Verify allocation uniqueness, allocate/free round trip,
 * and stats against usable frame counts.
 */
