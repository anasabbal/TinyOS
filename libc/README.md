# libc

## Purpose

Describe the role of `libc/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `syscall.c`
- `stdio.c`
- `stdlib.c`
- `string.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Provide the minimal user-space C API atop TinyOS syscalls. Define exact supported functions, errno behavior, formatting limits and user heap policy. Do not assume hosted libc or POSIX features that the kernel does not implement.
