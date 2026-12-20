/* IMPLEMENTATION GUIDE — user/init/main.c
 * Goal: be the first ELF user program and establish the initial userland service flow.
 * Use only libc/syscalls actually implemented. Confirm stdin/out/err setup, then launch
 * the shell with a clear path/argv and wait/reap policy. Decide what to do if shell exits
 * or cannot be executed (print an error, retry, or halt via exit). Keep a supervisor loop
 * bounded and avoid relying on environment variables or POSIX semantics until provided.
 * Test as an ordinary ring-3 process so invalid accesses cannot silently use kernel state.
 */
