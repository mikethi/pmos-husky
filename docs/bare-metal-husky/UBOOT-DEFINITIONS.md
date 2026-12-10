# Husky U-Boot definitions and implementation record


<!-- uboot-definitions-20261210T135816Z -->
## Update 20261210T135816Z

### Physical hardware definitions

The U-Boot board header (`u-boot-google-husky/husky.h`) and the
repository-level `uboothusky.cfg` are checked for the six physical DRAM
bank definitions and the UFS host/system-register constants.

Physical DRAM reference map:

| Bank | Base | Size |
|---:|---:|---:|
| 0 | `0x0000000080000000` | `0x80000000` |
| 1 | `0x0000000880000000` | `0x80000000` |
| 2 | `0x0000000900000000` | `0x80000000` |
| 3 | `0x0000000980000000` | `0x80000000` |
| 4 | `0x0000000A00000000` | `0x80000000` |
| 5 | `0x0000000A80000000` | `0x80000000` |

Total physical DRAM represented by these six reference ranges:
`0x300000000` bytes (12 GiB).

### U-Boot runtime map remains gated

This update deliberately does **not** change `CONFIG_NR_DRAM_BANKS`,
`dram_init()`, `dram_init_banksize()`, or FDT memory fixups.

The physical bank constants are hardware-reference definitions, not proof
that every byte in those banks is available to U-Boot allocators. Before
activating six banks, reconcile the complete reserved-memory map, firmware
handoff reservations, secure carve-outs, framebuffer, ramoops, and any
dynamic pools. Validate the chosen U-Boot version's bank-count support and
memory APIs first.

The current active bank count observed in defconfig was
`2`. It was preserved rather than silently changed.

### Required next implementation checks

1. Verify the exact U-Boot source revision and board build integration.
2. Verify all six bank boundaries against the target's memory map.
3. Reconcile all fixed and dynamic reservations and reject overlaps.
4. Define allocator-visible usable ranges, not merely physical ranges.
5. Update `dram_init()`, `dram_init_banksize()`, and FDT fixups together.
6. Validate relocation, stack, malloc, kernel, initrd, DTB, and fastboot
   buffers against the resulting usable-memory map.
7. Build and inspect the resulting U-Boot image before any device operation.

### Safety scope

This was a local source/configuration update only. No build, flash, reboot,
device write, staging, commit, push, or publication was performed.
