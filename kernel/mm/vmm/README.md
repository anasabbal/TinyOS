# vmm

## Purpose

Describe the role of `kernel/mm/vmm/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `vmm.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Manage x86_64 page tables and address spaces. Implement map/unmap/translate and permissions; share kernel mappings; flush TLB when needed; validate canonical addresses; and define who frees mapped frames.
