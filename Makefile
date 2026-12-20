# IMPLEMENTATION GUIDE — Makefile
# Goal: provide one reproducible entry point for compiling, linking, packaging, running,
# and checking TinyOS. Keep build rules declarative; do not hide source lists in scripts.
# 1. Set configurable tools: x86_64-elf-gcc/ld, NASM, Go, Limine, QEMU, xorriso and
#    image utilities. Allow command-line overrides and avoid absolute machine paths.
# 2. Define BUILD_DIR=build and separate kernel, user, tools, initramfs, ISO and test
#    output subdirectories so clean removes generated output only.
# 3. Use explicit C and assembly source lists. Compile kernel C as freestanding GNU11
#    with the README's no-red-zone/no-SIMD/no-PIE/kernel-model flags and warnings-as-
#    errors. Compile user C with the documented user ABI and link script. Assemble NASM
#    sources in ELF64 format. Generate .d dependencies with -MMD -MP and include them.
# 4. Link kernel objects with linker.ld and -nostdlib; ensure entry symbols and boot
#    request sections are retained. Link each user program separately.
# 5. Build Go tools with go build into build/tools. Build initramfs, stage Limine files,
#    create a hybrid boot ISO, and optionally create the data disk in ordered targets.
# 6. Add phony targets: all, kernel, user, tools, initramfs, iso, run, debug, test, clean.
#    run/debug should pass serial to stdio and attach GDB only in debug mode. test should
#    use a timeout and parse the project's deterministic PASS/FAIL output.
# 7. Make dependencies explicit: image depends on kernel/initramfs/config/boot files;
#    ISO depends on staged assets. Print useful command failures; never place outputs in
#    source directories. Verify incremental builds do not silently miss header changes.
