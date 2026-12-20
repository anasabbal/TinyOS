/* IMPLEMENTATION GUIDE — initramfs.c
 * Goal: expose boot-provided archive files as a read-only VFS filesystem. Confirm the
 * archive format (README specifies ustar) and module response contract. Validate each
 * 512-byte header is in bounds; parse octal fields without overflow, verify type/name,
 * calculate padded size safely, and stop at end markers. Handle prefix/name composition,
 * directories and unsupported types explicitly. Store references into module memory only
 * while that memory remains reserved; do not trust archive names as writable paths.
 * Implement lookup/read/readdir callbacks with file-offset and EOF checks. Malformed
 * archives should fail mount cleanly rather than fault. Test empty archive, padding,
 * nested paths, truncated headers and oversized declared files.
 */
