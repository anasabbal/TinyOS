# boot

## Purpose

Describe the role of `boot/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `entry.asm`
- `limine_requests.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

This directory owns the transition from Limine-controlled startup into C. Keep protocol request declarations, entry assembly, linker expectations and boot configuration consistent. Planned work: establish a known stack/state; preserve boot responses; verify the kernel image and boot module; report early failures over serial. Dependencies: Limine protocol and linker script. Completion: QEMU reaches kernel_main and GDB can inspect the entry handoff.
