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
 * Physical DRAM topology from the Omamobile Husky hardware reference.
 *
 * Six discontiguous 2-GiB banks = 12 GiB physical DRAM.
 * These are physical ranges, NOT yet the allocator-visible U-Boot map.
 *
 * Do not use these values to populate gd->bd->bi_dram until the complete
 * ABL/GSA/firmware reserved-memory map has been reconciled.
 */
#define HUSKY_PHYS_DRAM_BANK_COUNT 6
#define HUSKY_PHYS_DRAM_BANK0_BASE 0x0000000080000000ULL
#define HUSKY_PHYS_DRAM_BANK1_BASE 0x0000000880000000ULL
#define HUSKY_PHYS_DRAM_BANK2_BASE 0x0000000900000000ULL
#define HUSKY_PHYS_DRAM_BANK3_BASE 0x0000000980000000ULL
#define HUSKY_PHYS_DRAM_BANK4_BASE 0x0000000A00000000ULL
#define HUSKY_PHYS_DRAM_BANK5_BASE 0x0000000A80000000ULL
#define HUSKY_PHYS_DRAM_BANK_SIZE  0x0000000080000000ULL
#define HUSKY_PHYS_DRAM_TOTAL_SIZE 0x0000000300000000ULL

/*
 * UFS platform facts from the Husky Omamobile reference.
 * Constants describe hardware; they do not initialize the controller.
 */
#define HUSKY_UFS_HOST_BASE         0x13200000ULL
#define HUSKY_UFS_SYSREG_BASE       0x13020000ULL
#define HUSKY_UFS_IOCOHERENCY_OFF   0x0710
#define HUSKY_UFS_IOCOHERENCY_MASK  0x00000003
#define HUSKY_UFS_PMU_ISOLATION_OFF 0x3EC0
#define HUSKY_UFS_PMU_ISOLATION_MASK 0x00000001
#define HUSKY_UFS_REFCLK_HZ         38400000
#define HUSKY_UFS_UNIPRO_MCLK_HZ    178000000
#define HUSKY_UFS_LANES             2
#define HUSKY_UFS_HS_GEAR            4

/*
 * Board pin / PHY facts:
 *   REFCLK: GPH5-0
 *   RESET:  GPH5-1
 *   VCC_EN: GPP0-1
 *   Link:   HS-G4, two lanes, Series B
 *
 * GPIO numbering and mux encodings still require native U-Boot pinctrl
 * definitions. Do not write GPIO registers using these labels alone.
 */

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

#define HUSKY_UBOOT_RAM_SIZE HUSKY_PHYS_DRAM_BANK_SIZE
#define HUSKY_UBOOT_RAM_TOP 0x00000000F6200000ULL
#define HUSKY_FASTBOOT_BUF_ADDR 0x00000000B0000000ULL
#define HUSKY_FASTBOOT_BUF_SIZE 0x0000000010000000ULL
#endif /* __HUSKY_H */