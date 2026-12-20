// TinyOS bootable image builder.
// Parse flags, validate required inputs, stage the kernel/initramfs and Limine files,
// invoke required image utilities with context and report actionable errors. Keep output
// paths explicit and ensure generated artifacts stay under build/.
