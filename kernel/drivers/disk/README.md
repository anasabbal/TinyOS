# disk

## Purpose

Describe the role of `kernel/drivers/disk/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `disk.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Provide sector-level block access, not filesystem parsing. Decide the supported QEMU device and command protocol, describe device discovery, capacity, sector size and error/timeouts. Start read-only; verify known sectors before enabling writes.
