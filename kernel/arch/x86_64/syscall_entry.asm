; IMPLEMENTATION GUIDE — syscall_entry.asm
; Goal: implement the low-level SYSCALL boundary. Before user entry is allowed, C setup
; must configure EFER.SCE, STAR, LSTAR and SFMASK. SYSCALL stores user RIP in RCX and flags
; in R11, but does not switch stacks; use a safe per-CPU/current-task mechanism (commonly
; swapgs with a documented GS layout or a carefully designed entry trampoline) to get the
; kernel stack before touching untrusted user memory. Save all user registers needed for
; return and construct the syscall_frame expected by C. Pass number/arguments according to
; docs/syscall-table.md, preserving the special R10 fourth argument. Align stack before
; calling the dispatcher. On return validate user RIP/RSP/flags and selectors, restore
; state, and use sysretq only for a valid canonical user context; otherwise use a safer
; iretq/fault path. Document clobbers, interrupt masking and NMI behavior. Test invalid
; pointers and timer interrupts during syscall entry before treating the path as complete.
