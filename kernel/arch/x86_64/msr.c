/* IMPLEMENTATION GUIDE — msr.c
 * Goal: provide safe 64-bit rdmsr/wrmsr access and named MSR constants to architecture
 * setup. Implement read by combining EDX:EAX and write by splitting a uint64_t; constrain
 * ECX to the index and declare clobbers correctly. The instruction faults if unsupported
 * or called at the wrong privilege, so callers must check CPUID and invoke only in ring 0.
 * Keep register access here, while feature policy (which bits to enable and why) remains
 * in GDT/syscall/CPU initialization. For SYSCALL setup, callers configure EFER.SCE,
 * STAR, LSTAR and SFMASK with documented selector math and entry address. Never expose
 * arbitrary MSR writes to user programs. Log/read back critical setup in debug builds.
 */
