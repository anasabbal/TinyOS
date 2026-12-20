# init

## Purpose

Describe the role of `user/init/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `main.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

The first user process establishes the initial userland session, typically starting and reaping the shell. Keep policy small, use only implemented syscalls and define behavior if child startup fails.
