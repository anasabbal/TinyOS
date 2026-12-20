# tests

## Purpose

Describe the role of `tests/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files


## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Collect deterministic host-side and guest-side tests. Pure parsers/utilities should be testable on the host; kernel tests should use explicit PASS/FAIL lines and bounded QEMU runs. Include regression cases for each bug and malformed input cases for parsers.
