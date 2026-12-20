/* IMPLEMENTATION GUIDE — serial.c
 * Goal: make early, dependable COM1 output available before other kernel facilities.
 * Define register offsets/bits and COM1 port constants by name. Initialize interrupts
 * off, set divisor latch/baud, 8N1 line format, FIFO and modem control in hardware order.
 * Expose serial_init, serial_putc, serial_write/puts and optional receive routines via a
 * public header. Poll transmitter-ready with a bounded timeout to avoid hanging forever
 * on absent emulated hardware; decide whether timeout drops output or reports failure.
 * Handle carriage return/newline consistently. The early path must not allocate, lock
 * on an uninitialized scheduler, or recurse through console logging. Validate in QEMU
 * with -serial stdio and document baud assumptions for external serial capture.
 */
