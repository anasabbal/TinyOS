# mkimage

## Purpose

Describe the role of `tools/mkimage/` in TinyOS.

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

Validate required kernel, initramfs, Limine and ISO tool inputs; stage an exact boot tree; invoke external utilities with argument arrays and useful errors; produce a bootable ISO reproducibly. Keep BIOS/UEFI support explicit.
