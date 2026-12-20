/* IMPLEMENTATION GUIDE — fat32.c
 * Goal: mount and operate on FAT32 through the block-device API. Parse BPB fields from
 * little-endian bytes, validate sector/cluster sizes, FAT count, reserved sectors, total
 * sectors, root cluster and arithmetic before accessing disk. Derive FAT/data region
 * offsets and check every cluster index against volume bounds. Implement FAT entry reads,
 * cluster-chain traversal with cycle/length protection, 8.3 names first (long names only
 * if documented), directory iteration and read-only file access before writes. For write
 * support, update FAT copies and directory metadata consistently with rollback/error
 * handling. Never cast untrusted packed disk bytes to host structs without alignment and
 * endian care. Test crafted images and corrupt chains via host-side parser tests.
 */
