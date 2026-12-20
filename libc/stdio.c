/* IMPLEMENTATION GUIDE — libc/stdio.c
 * Goal: provide the small formatted/text I/O surface needed by init, shell and utilities.
 * Implement putchar/puts and printf-family formatting on top of write, respecting partial
 * writes and error returns. Decide whether streams are buffered; if so define buffer
 * ownership, flush behavior and process-exit handling. Support only documented format
 * specifiers initially and bound any temporary output storage. Do not call kernel kprintf
 * or depend on a hosted FILE implementation. Test formatting and output through a fake
 * write hook or QEMU console.
 */
