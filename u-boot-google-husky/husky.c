/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * HUSKY_V2026_10_SIX_BANK_DRAM
 *
 * Google Pixel 8 Pro (Husky), Tensor G3 / Zuma.
 *
 * U-Boot v2026.10 API:
 *   - gd->dram[] describes the physical DRAM banks.
 *   - gd->ram_size remains the first-bank working window.
 *   - relocation is kept below 4 GiB and below fixed firmware memory.
 */

#include <common.h>
#include <fdt_support.h>
#include <asm/global_data.h>
#include <configs/husky.h>

DECLARE_GLOBAL_DATA_PTR;

#if CONFIG_NR_DRAM_BANKS != HUSKY_PHYS_DRAM_BANK_COUNT
#error "Husky requires six physical DRAM bank entries"
#endif

#ifndef CONFIG_ARCH_FIXUP_FDT_MEMORY
#error "Enable CONFIG_ARCH_FIXUP_FDT_MEMORY for the six-bank FDT handoff"
#endif

#if HUSKY_PHYS_DRAM_TOTAL_SIZE != \
    (HUSKY_PHYS_DRAM_BANK_COUNT * HUSKY_PHYS_DRAM_BANK_SIZE)
#error "Husky physical DRAM map has inconsistent size constants"
#endif

/*
 * The six banks are physically distinct. Do not merge them into one
 * contiguous range: banks 1-5 begin above the 4 GiB boundary.
 */
static const phys_addr_t husky_dram_start[] = {
HUSKY_PHYS_DRAM_BANK0_BASE,
HUSKY_PHYS_DRAM_BANK1_BASE,
HUSKY_PHYS_DRAM_BANK2_BASE,
HUSKY_PHYS_DRAM_BANK3_BASE,
HUSKY_PHYS_DRAM_BANK4_BASE,
HUSKY_PHYS_DRAM_BANK5_BASE,
};

static const phys_size_t husky_dram_size[] = {
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
};

/*
 * U-Boot's ordinary allocator/relocator uses the first bank. The complete
 * physical map is separately exposed through gd->dram[] and the kernel FDT.
 *
 * Do not set gd->ram_size to 12 GiB: the banks are not contiguous and
 * CONFIG_RELOC_ADDR_TOP is deliberately disabled for this board.
 */
int dram_init(void)
{
gd->ram_size = HUSKY_UBOOT_RAM_SIZE;
return 0;
}

/*
 * U-Boot v2026.10 stores the bank array in global_data, not bd_info.
 */
int dram_init_banksize(void)
{
unsigned int i;

for (i = 0; i < ARRAY_SIZE(husky_dram_start); i++) {
gd->dram[i].start = husky_dram_start[i];
gd->dram[i].size = husky_dram_size[i];
}

return 0;
}

/*
 * Keep U-Boot relocation below the fixed cp-msi reservation at
 * 0xf6200000. This also keeps it below the ABL, ramoops, debug-log and
 * bootloader-log reservations near the top of bank 0.
 *
 * The final built image, malloc arena, stack and other reservations must
 * still fit in the available gap below this ceiling.
 */
phys_addr_t board_get_usable_ram_top(phys_size_t total_size)
{
phys_addr_t top = gd->ram_top;

(void)total_size;

if (top > HUSKY_UBOOT_RAM_TOP)
top = HUSKY_UBOOT_RAM_TOP;

return top;
}

#if defined(CONFIG_OF_BOARD_SETUP)
/*
 * Update only /memory. Do not rewrite /reserved-memory here: fixed
 * reservations and any ABL-inserted secure-memory nodes must survive.
 */
int ft_board_setup(void *blob, struct bd_info *bd)
{
u64 start[HUSKY_PHYS_DRAM_BANK_COUNT] = {
HUSKY_PHYS_DRAM_BANK0_BASE,
HUSKY_PHYS_DRAM_BANK1_BASE,
HUSKY_PHYS_DRAM_BANK2_BASE,
HUSKY_PHYS_DRAM_BANK3_BASE,
HUSKY_PHYS_DRAM_BANK4_BASE,
HUSKY_PHYS_DRAM_BANK5_BASE,
};
u64 size[HUSKY_PHYS_DRAM_BANK_COUNT] = {
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
HUSKY_PHYS_DRAM_BANK_SIZE,
};

(void)bd;

return fdt_fixup_memory_banks(blob, start, size,
      ARRAY_SIZE(start));
}
#endif
