# serial

## Purpose

Describe the role of `kernel/drivers/serial/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `serial.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Initialize COM1 early and provide bounded character/string output for diagnostics. Keep the code usable before heap, scheduler and normal console exist. Name register bits and ports, define timeout policy, and test with QEMU serial stdio.
