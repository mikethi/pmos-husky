#ifndef __HUSKY_H
#define __HUSKY_H

/*
 * Source of truth: uboothusky.cfg in the pmos-husky repository.
 * Copy this file to include/configs/husky.h in a U-Boot source tree.
 * Copy configs/husky_defconfig to configs/husky_defconfig in that tree.
 * See USAGE.md for full build instructions.
 */

/* Canonical normalized DRAM map: bare-metal-zuma.dts, 2 GiB total. */
#define HUSKY_DRAM_BASE          0x80000000ULL
#define HUSKY_DRAM_SIZE          0x80000000ULL
#define HUSKY_DRAM_END           (HUSKY_DRAM_BASE + HUSKY_DRAM_SIZE)

/*
 * Secure/firmware carve-out:
 * base from BL2 aligned constants; endpoint from the observed 0x92800000
 * carve-out boundary. Runtime ABL size confirmation remains outstanding.
 */
#define SECURE_DRAM_BASE         0x88800000ULL
#define SECURE_DRAM_SIZE         0x0A000000ULL
#define SECURE_DRAM_END          (SECURE_DRAM_BASE + SECURE_DRAM_SIZE)

/* Usable DRAM banks: the secure interval is excluded from both banks. */
#define HUSKY_DRAM_BANK0_BASE    HUSKY_DRAM_BASE
#define HUSKY_DRAM_BANK0_SIZE    (SECURE_DRAM_BASE - HUSKY_DRAM_BASE)
#define HUSKY_DRAM_BANK1_BASE    SECURE_DRAM_END
#define HUSKY_DRAM_BANK1_SIZE    (HUSKY_DRAM_END - HUSKY_DRAM_BANK1_BASE)
#define HUSKY_DRAM_USABLE_SIZE   (HUSKY_DRAM_BANK0_SIZE + HUSKY_DRAM_BANK1_SIZE)

/* Modern U-Boot generic fallback base; board code supplies both banks. */
#define CFG_SYS_SDRAM_BASE       HUSKY_DRAM_BASE

/* U-Boot link address is configured by CONFIG_TEXT_BASE. */

/* Kernel / DTB / ramdisk staging -- same arm64 convention */
#define KERNEL_LOAD_ADDR         0x80080000      /* text_offset from abl format str */
#define DTB_LOAD_ADDR            0x81000000
#define INITRD_LOAD_ADDR         0x84000000

#define __HUSKY_STR_VALUE(x)      #x
#define __HUSKY_STR(x)            __HUSKY_STR_VALUE(x)

/* Secure DRAM -- abl.bin: "secure dram base 0x%lx, size 0x%zx" */
/* bl2 shows carve-outs up through 0x92800000 before usable DRAM */
#define SECURE_DRAM_BASE         0x88800000      /* from bl2.bin aligned constants */
#define SECURE_DRAM_SIZE         0x0A000000      /* 160 MiB; ends at 0x92800000 */

/* UFS host -- from fstab.husky: /dev/block/platform/13200000.ufs */
#define UFS_BASE                 0x13200000

/* USB -- VID/PID confirmed in abl.bin binary */
#define USB_VID                  0x18D1          /* Google */
#define USB_PID_FASTBOOT         0x4EE7

/* Boot command
 * We stringify KERNEL_LOAD_ADDR at compile time rather than using $loadaddr
 * because $loadaddr may not be set in early U-Boot environments on this device.
 */
#define CONFIG_BOOTCOMMAND \
    "abootimg addr " __HUSKY_STR(KERNEL_LOAD_ADDR) "; bootm " __HUSKY_STR(KERNEL_LOAD_ADDR)

#endif /* __HUSKY_H */