/* IMPLEMENTATION GUIDE — elf.c
 * Goal: load a static ELF64 executable into a new user address space. Parse bytes with
 * explicit bounds checks; validate magic, class, little-endian encoding, version, x86_64
 * machine, header sizes, program-header table overflow and entry-point canonicality.
 * For each PT_LOAD, validate file/memory sizes and address arithmetic, map page-aligned
 * user pages with segment permissions, copy file bytes and zero BSS. Avoid W+X pages;
 * account for segments sharing a page and reject unsupported dynamic/interpreter entries.
 * Build a bounded argc/argv/environment layout on the user stack with ABI alignment,
 * then return entry RIP and stack pointer for process creation. On every error unwind
 * mapped frames and tables. Test malformed headers, truncated files, BSS and permissions.
 */
