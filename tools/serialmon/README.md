# serialmon

## Purpose

Describe the role of `tools/serialmon/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `main.go`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Connect to a configured QEMU serial stream/socket and display or capture bytes without unbounded buffering. Provide CLI flags, clean shutdown and meaningful connection errors; preserve raw logs when capture is requested.
