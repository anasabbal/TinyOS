# ipc

## Purpose

Describe the role of `kernel/ipc/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `pipe.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Implement communication primitives that integrate with scheduler wait queues and VFS descriptors. Define blocking, EOF, writer/reader lifetime, wakeup and cleanup behavior. Never hold a lock across scheduling.
