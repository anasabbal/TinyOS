/* IMPLEMENTATION GUIDE — console.c
 * Goal: present one text-output API to kernel logs while forwarding to available output
 * devices. Define backend registration/init contracts; serial must remain available as
 * the reliable early and panic path. If framebuffer text is implemented, consume Limine
 * framebuffer metadata, validate dimensions/pitch/bpp, render a PSF or other documented
 * font, handle scrolling and clipping, and avoid assuming pitch equals width*bpp. Keep
 * formatting in kernel/lib/printf.c to avoid duplicate formatters. Decide behavior when
 * one backend fails and whether output is safe in interrupt context. Prevent recursive
 * logging during backend initialization. Test serial-only boot and framebuffer output.
 */
