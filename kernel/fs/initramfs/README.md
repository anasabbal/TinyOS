# initramfs

## Purpose

Describe the role of `kernel/fs/initramfs/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `initramfs.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Expose the Limine-provided ustar archive through read-only VFS callbacks. Validate headers and sizes, respect 512-byte padding, bound names and keep module pages reserved while referenced. Test malformed archives as well as normal files.
