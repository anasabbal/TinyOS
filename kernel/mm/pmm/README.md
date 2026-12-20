# pmm

## Purpose

Describe the role of `kernel/mm/pmm/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `pmm.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Manage usable physical 4 KiB frames from the Limine memory map. Reserve every non-usable range and bootstrap data; return physical addresses consistently; expose statistics and detect invalid/double frees.
