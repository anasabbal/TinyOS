# init

## Purpose

Describe the role of `kernel/init/` in TinyOS.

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

Own top-level kernel entry and boot sequencing. Validate boot responses first, initialize prerequisites before consumers and fail visibly on errors. Keep stage order in one place; subsystem internals remain in their modules.
