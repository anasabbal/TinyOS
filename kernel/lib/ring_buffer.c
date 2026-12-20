/* IMPLEMENTATION GUIDE — ring_buffer.c
 * Goal: provide caller-storage FIFO operations for IRQ-produced input and other streams.
 * Define whether capacity uses all slots or reserves one sentinel slot; expose init,
 * push, pop, peek and count/capacity with explicit full/empty return codes. Keep head and
 * tail arithmetic correct for arbitrary capacities (do not assume power-of-two unless
 * enforced). No allocation and no implicit locking. If single-producer/single-consumer
 * lock-free use is intended, document memory ordering and architecture assumptions;
 * otherwise require caller synchronization. Test wraparound, capacity one, full/empty
 * transitions and byte values including zero.
 */
