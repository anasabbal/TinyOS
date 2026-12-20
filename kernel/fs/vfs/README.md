# vfs

## Purpose

Describe the role of `kernel/fs/vfs/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `vfs.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Define common vnode/file operations, mounts, path resolution and per-process descriptor semantics. Keep format-specific parsing out of VFS. Specify ownership, offsets, errors, mount behavior and reference counts before implementing syscalls.
