# loader

## Purpose

Describe the role of `kernel/loader/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `elf.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Load validated executable formats into a process address space. The ELF loader must check every file offset, size and address; map segment permissions safely; zero BSS; build the user stack; and unwind all resources on failure.
