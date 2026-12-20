/* IMPLEMENTATION GUIDE — gdt.c
 * Goal: install the descriptors required for kernel execution, user mode and task stack
 * switching. Define packed 8-byte code/data descriptors plus the 16-byte TSS descriptor;
 * use static assertions for sizes and named selectors. Follow docs/syscall-table.md's
 * selector arithmetic exactly: kernel code/data then user data/code in the required
 * STAR arrangement, plus TSS. Long mode ignores most segment bases but privilege and
 * descriptor types still matter. Initialize TSS.RSP0 to the current task's kernel stack
 * top, set IST entries for double fault (and any planned NMI), and set the I/O bitmap
 * limit to deny user port I/O. Load GDTR with lgdt, reload CS via a far return/jump, reload
 * data segments, and execute ltr. Ensure TSS descriptor base/limit are encoded correctly.
 * Later task switches must update RSP0. Document who owns stacks and when they are valid.
 */
