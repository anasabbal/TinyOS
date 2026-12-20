# shell

## Purpose

Describe the role of `user/shell/` in TinyOS.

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

Interactive command interpreter. Start with bounded line input and simple argument splitting; add quoting, pipes, path search or job control only when corresponding semantics exist. Keep parser logic testable apart from terminal I/O.
