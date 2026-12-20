# fat32

## Purpose

Describe the role of `kernel/fs/fat32/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `fat32.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Implement FAT32 as a block-backed filesystem. Begin with strict BPB validation and read-only traversal; use explicit little-endian decoding, cluster bounds and cycle protection. Add writes only after allocation and metadata update semantics are clear.
