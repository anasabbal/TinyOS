/* IMPLEMENTATION GUIDE — boot/limine_requests.c
 * Goal: declare protocol requests whose responses kernel initialization needs. Use the
 * official Limine headers/version pinned by the project, not hand-guessed structure
 * layouts. Request base revision support, memory map, HHDM, framebuffer and module list;
 * request RSDP or other data only when a planned subsystem consumes it. Put request IDs
 * and start/end markers in the sections required by that protocol and linker script.
 * Define each request object with the correct revision and expose a narrow accessor or
 * documented global pointer to the response. At startup, check both request response and
 * every nested pointer/count before use. Document ownership/lifetime: bootloader data may
 * be borrowed and must be reserved until copied or no longer needed. Test a missing
 * optional response and ensure failure messages can print over serial.
 */
