# x86_64

## Purpose

Describe the role of `kernel/arch/x86_64/` in TinyOS.

## Responsibilities

- Implement the module described in the project README and architecture docs.

## Public interface

Public kernel APIs belong in `kernel/include/`.

## Planned files

- `gdt.c`
- `idt.c`
- `isr.c`
- `isr_stubs.asm`
- `context_switch.asm`
- `syscall_entry.asm`
- `cpu.c`
- `io.c`
- `msr.c`

## Dependencies

See `docs/architecture.md` and the repository README.

## How to test

Add deterministic module self-tests as implementation is added.

## Resources

See `docs/resources.md`.

## Milestone

See `docs/roadmap.md`.
## Detailed implementation plan

Own CPU tables, interrupt/syscall entry, port I/O, MSR access and context switching. Assembly/C frame layouts and selector constants are shared contracts and must be documented together. Build exceptions before enabling interrupts; feature-detect optional CPU capabilities; test faults and privilege transitions under QEMU/GDB.
