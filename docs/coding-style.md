<!-- Contributor rules: define C, NASM, Go, documentation, build, testing, and review conventions. Keep examples consistent with the actual toolchain and repository. -->

# Coding Style

Rules for C, assembly, Go and documentation in TinyOS. The goal is code that is easy to read, hard to misuse and simple to debug. When in doubt, choose the clearer option.

---

## 1. General principles

1. Clarity beats cleverness.
2. Small functions that do one thing.
3. No hidden state: prefer passing arguments over globals.
4. Every module has one header with a documented public API.
5. Comment *why*, not *what*.
6. If you cannot see it on serial, it does not exist: log important events.
7. Warnings are errors.

---

## 2. C rules (kernel, libc, user programs)

### 2.1 Language and compiler
- Standard: `-std=gnu11`
- Flags for the kernel: `-ffreestanding -fno-stack-protector -fno-pic -fno-pie -mno-red-zone -mno-mmx -mno-sse -mno-sse2 -mcmodel=kernel -Wall -Wextra -Werror`
- No floating point in the kernel.
- No VLAs (variable length arrays) and no `alloca` in the kernel.
- No recursion in the kernel unless depth is provably small (stack is only 16 KiB).

### 2.2 Formatting
- Indentation: 4 spaces, no tabs.
- Line length: 100 characters maximum.
- Braces on the same line for control statements, on a new line for function definitions:

```c
int pmm_alloc(size_t count)
{
    if (count == 0) {
        return -EINVAL;
    }
    ...
}
```

- Always use braces, even for one-line `if` bodies.
- One statement per line. One variable declaration per line.
- Space after keywords (`if (`, `for (`, `while (`), no space after function names.
- Pointer star attaches to the name: `char *name`.

### 2.3 Naming

| Item | Style | Example |
|---|---|---|
| Functions | `module_action` snake_case | `pmm_alloc_frame`, `vmm_map` |
| Static (private) functions | same, no prefix required | `find_free_bit` |
| Types | snake_case with `_t` | `task_t`, `page_table_t` |
| Structs | `struct name` | `struct vnode` |
| Enums | snake_case, values UPPER with module prefix | `TASK_READY` |
| Constants and macros | UPPER_SNAKE_CASE | `PAGE_SIZE`, `PORT_COM1` |
| Global variables | `g_` prefix, avoid when possible | `g_tick_count` |
| Files | lowercase, underscores | `page_fault.c` |
| Header guards | `TINYOS_<PATH>_H` | `TINYOS_MM_PMM_H` |

Public functions always start with their module name. This makes the origin of any call obvious.

### 2.4 Types
- Use fixed-width types: `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t`, `int64_t`.
- Use `size_t` for sizes and counts, `uintptr_t` for addresses stored as integers.
- Define distinct types for addresses to avoid mixing them:

```c
typedef uint64_t phys_addr_t;
typedef uint64_t virt_addr_t;
```

- Never assume `int` or `long` size.
- Use `bool` from `<stdbool.h>` for flags.
- Mark packed hardware structures with `__attribute__((packed))` and add a static assertion for their size.

### 2.5 Headers
- Public interface lives in `kernel/include/`.
- Private headers stay inside the module folder.
- Headers contain declarations, types and `static inline` helpers only. No variable definitions.
- Include what you use, in this order: matching header, other kernel headers, standard freestanding headers.
- No circular includes. Use forward declarations if needed.

### 2.6 Error handling
- Functions that can fail return a negative error code (`-ENOMEM`) or `NULL` for pointers.
- Callers must check every return value.
- Use a single exit with `goto cleanup` for functions that free several resources.
- `panic()` only for unrecoverable kernel bugs, never for bad user input.
- Use `kassert(condition)` for invariants. Do not remove asserts to "optimise".

### 2.7 Memory
- Every `kmalloc` has a matching `kfree` on every path.
- Zero memory you hand out unless there is a performance reason not to.
- Check sizes for overflow before multiplying (`count * size`).
- Never return a pointer to stack memory.
- Debug builds: poison freed memory with `0xDE`, new memory with `0xCD`.

### 2.8 Concurrency and interrupts
- Document in the function comment whether it may be called from an interrupt handler.
- Interrupt handlers must be short: no heap allocation, no blocking, no long loops.
- Protect shared data with a spinlock or by disabling interrupts for a few instructions.
- Never hold a lock across a context switch or a blocking call.
- Always restore the previous interrupt state (save flags, disable, restore) rather than blindly calling `sti`.

### 2.9 Hardware access
- All port numbers, MSR numbers, register bits and flags are named constants. No magic numbers.
- Use `volatile` for memory-mapped I/O.
- Wrap `in`/`out`/`rdmsr`/`wrmsr` in small inline functions in `kernel/arch/x86_64/`.
- When behaviour is non-obvious, cite the manual:

```c
/* IA32_EFER.SCE must be set before syscall is usable.
 * Intel SDM Vol. 3A, 5.8.8 */
```

### 2.10 Comments
- Every public function in a header has a comment: what it does, parameters, return values, context it may be called from.
- Use `/* ... */` for multi-line, `//` allowed for short notes.
- No commented-out code in commits.
- Use `TODO(name):` and `FIXME:` and keep them searchable. Do not leave them at milestone completion without an issue.

Function comment template:

```c
/*
 * pmm_alloc_frame - allocate one physical 4 KiB frame
 *
 * Returns: physical address of the frame, or 0 if out of memory.
 * Context: may be called with interrupts enabled; not from an IRQ handler.
 */
phys_addr_t pmm_alloc_frame(void);
```

### 2.11 Logging

| Macro | Use |
|---|---|
| `klog_info(...)` | Normal events, module init |
| `klog_warn(...)` | Unexpected but recoverable |
| `klog_err(...)` | Failure |
| `klog_debug(...)` | Only when `CONFIG_DEBUG=1` |

- Each module prints one line when initialising: `[INFO] pmm: 245 MiB free in 62720 frames`.
- Do not log inside tight loops or in the timer interrupt except behind a debug flag.

---

## 3. Assembly rules (NASM)

- Syntax: Intel, NASM.
- Files end with `.asm`; one concern per file (`isr_stubs.asm`, `switch.asm`, `syscall_entry.asm`).
- Every global symbol has a comment block: purpose, inputs, outputs, clobbered registers.
- Labels: lowercase with underscores; local labels start with `.`.
- Respect the System V AMD64 ABI when calling C: first arguments in `rdi, rsi, rdx, rcx, r8, r9`; callee-saved are `rbx, rbp, r12-r15`; the stack must be 16-byte aligned at the `call` instruction.
- Clear the direction flag (`cld`) before calling C from an interrupt.
- Keep assembly as short as possible; move logic into C.
- Document the stack layout of every frame you build (interrupt frame, context-switch frame).

Example header:

```nasm
; switch_to - switch from one task to another
; in:  rdi = pointer to old task's saved-rsp slot
;      rsi = new task's saved rsp
; out: none (returns in the context of the new task)
; clobbers: none visible to the caller (callee-saved registers are preserved
;           per task)
```

---

## 4. Go rules (host tools)

- Format with `gofmt` (or `goimports`). Run `go vet` and keep it clean.
- One tool per folder under `tools/`, each with its own `main.go` and `README.md`.
- Use the standard library when possible; avoid heavy dependencies.
- Handle every error; wrap with context: `fmt.Errorf("read image %s: %w", path, err)`.
- Exit codes: `0` success, `1` failure, `2` usage error.
- Every tool prints usage with `-h`.
- Use `context` with timeouts when starting QEMU. A hung kernel must never hang the test run.
- Put reusable code in `internal/` packages and test them with `go test`.
- Names: exported `CamelCase`, unexported `camelCase`, files `snake_case.go`.

---

## 5. Makefile and scripts

- Variables in UPPER_CASE at the top.
- Use automatic header dependency generation (`-MMD -MP`).
- All build output goes to `build/`.
- Phony targets declared with `.PHONY`.
- Shell scripts start with `set -euo pipefail` and live in `scripts/`.
- No hard-coded absolute paths.

---

## 6. Documentation rules

- Every folder has a `README.md` with these sections: Purpose, Responsibilities, Public interface, Planned files, Dependencies, How to test, Resources, Milestone.
- Update the README in the same commit that changes the behaviour.
- Design decisions go in `docs/`, short learning notes in `docs/devlog.md`.
- Write in plain English. Short sentences. Tables for lists of facts.
- Diagrams in ASCII so they diff well in git.

---

## 7. Git workflow

- `main` must always build and boot.
- One branch per milestone step: `m4-pmm`, `m6-scheduler`.
- Small commits, one logical change each.
- Commit message format:

```
module: short summary in imperative mood

Optional body explaining why, not what.
```

Examples: `pmm: add contiguous frame allocation`, `arch: fix IDT gate type for traps`.

- Tag finished milestones: `m0`, `m1`, ...
- Do not commit build output, ISO images or editor files (`.gitignore`).

---

## 8. Testing rules

- Every module ships with a self-test using the `[TEST] name ... PASS/FAIL` format.
- Tests are deterministic: no dependence on timing unless that is the point.
- Bug fixed means a regression test added.
- Host-side unit tests for pure logic (printf, bitmap, tar parser, FAT32 parser).
- The kernel exits QEMU with a status code through the debug-exit device when running tests.

---

## 9. Review checklist (before every commit)

- [ ] Builds with no warnings
- [ ] Boots and passes the self-tests in QEMU
- [ ] All return values checked
- [ ] No magic numbers
- [ ] No new global state without a reason
- [ ] Public API documented in the header
- [ ] User pointers validated (if it touches syscalls)
- [ ] Interrupt safety considered
- [ ] Module README updated
- [ ] Commit message follows the format

---

## 10. Things to avoid

- Clever macros that hide control flow
- Deep nesting (more than 3 levels: split the function)
- Functions longer than about 60 lines
- Unbounded loops without a timeout when waiting on hardware
- Copy-pasting code from other projects without understanding it
- Fixing a bug without understanding why it happened
- Silent failures: if something goes wrong, log it