; IMPLEMENTATION GUIDE — context_switch.asm
; Goal: switch kernel execution between scheduler tasks while preserving the C ABI.
; Agree on the C signature and task context layout first (for example save old RSP via
; RDI and load new RSP via RSI). Save exactly the callee-saved registers required by
; SysV (RBX, RBP, R12-R15) plus a return address/flags if the chosen frame needs them.
; Restore the new task's frame and RET into its saved instruction position. Define a
; separate first-task stack constructor in scheduler.c that produces precisely this
; layout and enters a C trampoline with correct 16-byte call alignment. Decide where
; CR3 and TSS.RSP0 are changed; keep architecture state update ordering explicit. Never
; switch from an interrupt frame with a different layout unless that path is designed.
; Document every stack slot and verify with a two-task yield test under QEMU/GDB.
