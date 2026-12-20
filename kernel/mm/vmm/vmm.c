/* IMPLEMENTATION GUIDE — vmm.c
 * Goal: manage 4-level x86_64 paging and per-process address spaces. Define typed page
 * flags and helpers for PML4/PDPT/PD/PT indices, canonicality and page alignment. Implement
 * map (allocate intermediate tables as needed), unmap, translate, address-space create/
 * destroy and kernel-half copy/share. Every intermediate table is a PMM frame accessed
 * through HHDM; never confuse its physical address with a pointer. On user mappings set
 * US at every level; enforce W^X and keep page zero unmapped. Handle 1 GiB/2 MiB entries
 * only if deliberately supported. Invalidate TLB for changed active mappings and reload
 * CR3 on address-space switch. Enable NX only after feature detection and EFER setup.
 * Define ownership when unmapping leaf pages (does VMM free frames or caller?). Page
 * faults must report address and cause, then resolve only documented demand cases. Test
 * map/read/write/unmap, permission faults, translation and kernel-half consistency.
 */
