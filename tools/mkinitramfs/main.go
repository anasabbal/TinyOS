// TinyOS initramfs packer.
// Walk input files deterministically, create a valid ustar archive with correct metadata
// and padding, reject unsupported paths/types, and write the requested output safely.
// Keep the format compatible with kernel/fs/initramfs/initramfs.c.
