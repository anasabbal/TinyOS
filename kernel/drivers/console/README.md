# console

## Purpose

Describe the role of `kernel/drivers/console/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `console.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Provide a stable text output surface. Serial is the early/panic backend; framebuffer support consumes validated bootloader metadata. Define initialization order, newline behavior, scrolling and interrupt-context limits. Test captured serial output before graphical rendering.
