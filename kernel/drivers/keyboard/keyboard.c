/* IMPLEMENTATION GUIDE — keyboard.c
 * Goal: turn PS/2 keyboard events into buffered key input. Initialize controller/device
 * only after checking status and waiting with timeouts. IRQ1 handler reads port 0x60 once
 * per event, recognizes set-1 make/break codes and 0xE0 extended prefix, tracks Shift,
 * Ctrl, Alt and Caps state, translates via explicit US layout tables, then enqueues a
 * key event/ASCII byte. Never block or print from the IRQ handler. Expose a nonblocking
 * poll and a blocking getchar that sleeps on a wait queue once scheduling exists. Handle
 * buffer full policy, Backspace and modifier release correctly. Test shifted letters,
 * Caps interaction, extended keys and input bursts in QEMU.
 */
