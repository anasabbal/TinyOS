# keyboard

## Purpose

Describe the role of `kernel/drivers/keyboard/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `keyboard.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Convert PS/2 scan events to key events/ASCII and buffer them for consumers. Separate IRQ capture from blocking reads. Track make/break, modifiers and extended prefixes; define overflow and layout policy. Test bursts and modifier combinations.
