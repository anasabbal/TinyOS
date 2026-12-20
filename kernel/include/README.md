<!-- Public kernel API directory: add one focused header per subsystem here. Declare shared types, constants, and documented function contracts only; keep private declarations inside their module, include dependencies explicitly, and use path-derived TINYOS_* include guards. -->

# include

## Purpose

Describe the role of `kernel/include/` in TinyOS.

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

This is the public kernel API boundary. Add focused headers for shared types/constants/functions; document every public function, context constraints and errors. Keep definitions out of headers, avoid cycles, use path-derived guards, and leave private structures within modules when possible.
