# syscall

## Purpose

Describe the role of `kernel/syscall/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `dispatch.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Translate the stable syscall ABI into kernel subsystem operations. Validate all values and user memory, copy safely, return documented negative errors and use scheduler wait queues for blocking work. Keep syscall numbers in sync with docs and libc.
