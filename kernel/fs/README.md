# fs

Describe the purpose and planned contents of `kernel/fs/` here.
## Detailed implementation plan

Filesystem layer contains the VFS contract plus individual filesystem implementations. VFS resolves paths/descriptors; each filesystem validates and interprets its own backing data. Block devices are dependencies only for disk filesystems; initramfs uses boot module memory.
