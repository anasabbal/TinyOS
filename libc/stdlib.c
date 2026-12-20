/* IMPLEMENTATION GUIDE — libc/stdlib.c
 * Goal: implement core process/runtime utilities required by user programs, not a full
 * hosted standard library. Add exit/abort behavior through syscalls, errno storage and
 * simple conversion helpers as planned. If malloc/free are placed here, define the user
 * heap strategy via sbrk, alignment, metadata, overflow and failure behavior; keep it
 * independent of kernel heap. Avoid unsupported locale, environment or POSIX assumptions.
 * Test every exported function and document the deliberate API subset in libc README.
 */
