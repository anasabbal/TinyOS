/* IMPLEMENTATION GUIDE — idt.c
 * Goal: install all 256 IDT gates before enabling interrupts. Define a packed 16-byte
 * gate with compile-time size assertion and one array aligned appropriately. Populate
 * exception vectors 0–31 from assembly stub symbols; populate IRQ vectors only after the
 * PIC/APIC mapping is selected, and install a safe default for unused vectors. Specify
 * selector 0x08, interrupt/trap gate type, present bit, and IST index deliberately.
 * Only allow user-callable gates where intended (e.g. do not expose arbitrary IRQs at
 * DPL3). Load IDTR after all entries are valid. Keep handler registration separate from
 * descriptor construction and document whether runtime updates require interrupts off.
 * Test divide-by-zero, page fault, breakpoint and an unexpected vector.
 */
