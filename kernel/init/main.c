/* IMPLEMENTATION GUIDE — main.c
 * Goal: be the single ordered C entry from boot assembly and turn bootloader state into
 * a running system. First initialize serial and minimal logging, then validate Limine
 * responses and record reserved regions. Initialize CPU tables/exception handling before
 * enabling interrupts; initialize PMM before VMM/heap; initialize drivers before services
 * that consume them; start scheduler before launching user tasks; mount initramfs before
 * loading /init. Split each stage into a named function with checked return values and a
 * one-line serial status log. Keep boot order explicit and explain dependencies. Do not
 * enable interrupts until IDT/controller state is valid. On unrecoverable boot failure,
 * print context and halt; do not continue with partially initialized memory management.
 */
