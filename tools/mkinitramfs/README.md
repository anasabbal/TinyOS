# mkinitramfs

## Purpose

Describe the role of `tools/mkinitramfs/` in TinyOS.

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

Walk input trees deterministically and write valid ustar headers, checksums, file data and 512-byte padding. Reject unsupported file types/path escapes, preserve required modes and test with the kernel parser.
