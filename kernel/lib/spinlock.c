/* IMPLEMENTATION GUIDE — spinlock.c
 * Goal: protect very short shared structures on the current single-core system and later
 * SMP. Define lock initialization and acquire/release with atomic exchange/CAS and memory
 * barriers. Provide irq-save variants that capture prior IF, disable local interrupts,
 * acquire, then release and restore exactly the captured state. Avoid deadlock if an IRQ
 * can re-enter code holding the lock. Debug builds may record owner/held state. A lock is
 * never held across blocking, scheduling, long polling, allocation that can recurse, or
 * console output. Test contention on host where possible and interrupt reentrancy rules
 * in QEMU; document whether recursion is forbidden (normally yes).
 */
