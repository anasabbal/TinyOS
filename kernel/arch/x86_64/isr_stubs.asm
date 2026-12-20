; IMPLEMENTATION GUIDE — isr_stubs.asm
; Goal: turn CPU exception/IRQ entry state into one stable C frame and return with iretq.
; Consult the Intel manual for which exceptions push an error code. For vectors without
; one, push a synthetic zero; push the vector for every stub. Save general-purpose regs
; in a documented order, clear DF, and preserve the original frame pointer for diagnostics.
; Before calling isr_dispatch, align RSP to the SysV ABI requirement without losing the
; frame address. Account for the CPU's privilege-change stack frame (SS/RSP only on ring
; transition) and do not assume one layout covers both without explicit representation.
; Restore registers, discard vector/error slots, and iretq. Generate repetitive stubs with
; NASM macros but retain readable symbols/tables for IDT setup. Test error-code and no-
; error-code vectors, ring-3 entry later, and stack alignment in a debugger.
