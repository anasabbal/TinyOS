# user

Describe the purpose and planned contents of `user/` here.
## Detailed implementation plan

Contains ring-3 programs built independently from the kernel. Programs use libc and documented syscall ABI only, have a user linker setup, and must handle syscall failures and malformed input. Keep kernel headers out of user code.
