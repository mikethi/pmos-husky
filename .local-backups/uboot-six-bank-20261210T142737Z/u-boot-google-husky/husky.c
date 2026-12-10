// SPDX-License-Identifier: GPL-2.0+
/*
 * Google Pixel 8 Pro (Husky) board memory-map integration.
 *
 * This code describes already-initialized DRAM. It does not train or
 * initialize the Tensor G3 LPDDR controller.
 */

#include <common.h>
#include <fdt_support.h>
#include <asm/global_data.h>
#include <configs/husky.h>

DECLARE_GLOBAL_DATA_PTR;

#if CONFIG_NR_DRAM_BANKS != 2
#error "Husky memory map requires CONFIG_NR_DRAM_BANKS=2"
#endif

int dram_init(void)
{
/*
 * Total usable RAM excludes [SECURE_DRAM_BASE, SECURE_DRAM_END).
 * The two physical banks are populated separately below.
 */
gd->ram_size = HUSKY_DRAM_USABLE_SIZE;

return 0;
}

int dram_init_banksize(void)
{
gd->bd->bi_dram[0].start = HUSKY_DRAM_BANK0_BASE;
gd->bd->bi_dram[0].size = HUSKY_DRAM_BANK0_SIZE;

gd->bd->bi_dram[1].start = HUSKY_DRAM_BANK1_BASE;
gd->bd->bi_dram[1].size = HUSKY_DRAM_BANK1_SIZE;

return 0;
}

#if defined(CONFIG_OF_BOARD_SETUP)
int ft_board_setup(void *blob, struct bd_info *bd)
{
u64 start[2] = {
HUSKY_DRAM_BANK0_BASE,
HUSKY_DRAM_BANK1_BASE,
};
u64 size[2] = {
HUSKY_DRAM_BANK0_SIZE,
HUSKY_DRAM_BANK1_SIZE,
};

(void)bd;

/*
 * Keep the kernel's /memory reg property consistent with U-Boot's
 * bank map. This prevents Linux from treating the secure interval
 * as ordinary System RAM.
 */
return fdt_fixup_memory_banks(blob, start, size, ARRAY_SIZE(start));
}
#endif
