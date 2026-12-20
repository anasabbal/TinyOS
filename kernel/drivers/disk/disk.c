/* IMPLEMENTATION GUIDE — disk.c
 * Goal: define sector-level storage access below filesystems. First decide the emulated
 * hardware interface supported by QEMU (README suggests a data disk; docs mention ATA
 * PIO as a later option) and document the expected device attachment. Define block device
 * structure with sector size/count, read/write callbacks, status and error conventions.
 * If implementing ATA PIO, identify primary/secondary channel and master/slave, wait for
 * BSY/DRQ with finite timeouts, select LBA28/LBA48 limits, issue commands in correct
 * order, transfer words safely, and handle ERR/DF status. Do not assume a disk exists.
 * Keep filesystem logic out; provide aligned sector operations and eventually a cache
 * above this layer. Protect shared channel state and do not block from IRQ context. Test
 * read-only identification and known-sector round trips in QEMU before enabling writes.
 */
