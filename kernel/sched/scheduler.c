/* IMPLEMENTATION GUIDE — scheduler.c
 * Goal: create kernel tasks and choose which ready task runs. Define task states, task
 * control block (ID, saved stack pointer, kernel stack base/top, address space, state,
 * queue links, parent/exit data as milestones need them) and a single run-queue policy.
 * Implement scheduler_init, task_create, yield, block/wakeup, exit and timer preemption
 * incrementally. Build initial stack frames matching context_switch.asm exactly; every
 * task gets aligned 16 KiB stack plus an unmapped guard page when VMM supports it. On a
 * switch, update current task, CR3 if needed and TSS.RSP0 before user execution. Define
 * interrupt nesting/preemption rules and never hold a spinlock while switching. Start
 * with cooperative kernel threads, then test timer-driven round robin, sleeping and exit.
 */
