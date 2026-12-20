/* IMPLEMENTATION GUIDE — libc/syscall.c
 * Goal: centralize the user-mode transition and error convention for libc wrappers. Make
 * one small inline-assembly helper accepting syscall number and up to six arguments in
 * RAX/RDI/RSI/RDX/R10/R8/R9. Declare RCX, R11 and memory clobbers, preserve callee-saved
 * registers, and ensure the compiler sees the result. Kernel returns negative errno
 * values; libc should translate only values in the documented error range to -1 and set
 * thread/process errno. Avoid exposing a generic unsafe interface as public API. Verify
 * the assembly against syscall_entry.asm and the table; add wrappers in focused files.
 */
