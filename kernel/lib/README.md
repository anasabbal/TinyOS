# lib

## Purpose

Describe the role of `kernel/lib/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `memory.c`
- `string.c`
- `printf.c`
- `panic.c`
- `bitmap.c`
- `list.c`
- `ring_buffer.c`
- `spinlock.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Provide only the freestanding primitives required by the kernel: memory/string functions, formatting, panic/assert, bitmap/list/ring buffer and locks. These may run before heap initialization, so avoid hidden allocation and document concurrency assumptions.
