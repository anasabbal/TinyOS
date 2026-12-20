/* IMPLEMENTATION GUIDE — dispatch.c
 * Goal: expose the documented syscall ABI while containing untrusted user input. Define
 * syscall frame and handler signature; use a bounded table indexed by stable numbers in
 * docs/syscall-table.md. Unknown numbers return -ENOSYS. For each handler validate fd,
 * flags, lengths, pointer+length overflow, user-range bounds and actual mappings; copy
 * through copy_from_user/copy_to_user helpers that safely handle page boundaries/faults.
 * Never directly dereference a user pointer or panic for invalid arguments. Implement
 * initial write/read/exit/getpid first, then file/process/IPC calls as their subsystems
 * exist. Ensure blocking calls release locks and sleep via scheduler queues. Keep errno
 * conversion in libc, not the kernel. Add per-call tests for valid and invalid arguments.
 */
