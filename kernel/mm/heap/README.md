# heap

## Purpose

Describe the role of `kernel/mm/heap/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `heap.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Provide kmalloc/kfree backed by PMM/VMM pages. Define alignment, growth, freeing, zeroing, debugging and interrupt-safety policies. The heap cannot be used until paging and frame allocation are ready.
