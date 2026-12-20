# testrunner

## Purpose

Describe the role of `tools/testrunner/` in TinyOS.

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

Run host tests and QEMU guest tests as bounded subprocesses. Capture serial output, recognize stable test result markers, report timeout/exit/log context and return conventional status codes.
