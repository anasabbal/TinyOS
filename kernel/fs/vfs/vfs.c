/* IMPLEMENTATION GUIDE — vfs.c
 * Goal: provide a filesystem-independent API and route paths to mounted implementations.
 * Define vnode metadata, file object (node, offset, flags, ops), per-process descriptor
 * table, filesystem operations and mount entries in public headers. Implement path
 * normalization/resolution for slash, ., .. and mount boundaries with a maximum length.
 * Add open/read/write/close/lseek/stat/readdir and directory/device behavior in stages.
 * Validate descriptor indices, access flags and offset overflow; define object reference
 * counting and close semantics. VFS owns routing and common checks, while filesystem
 * drivers own on-disk/archive parsing. Support devfs nodes only when a backend registers
 * them. Test root mount, missing paths, directories, descriptor lifetime and errors.
 */
