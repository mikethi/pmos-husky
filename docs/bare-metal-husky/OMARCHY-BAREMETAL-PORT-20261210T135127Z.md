# Omamobile / Omarchy Husky to Bare-Metal Port

## Scope

Target: Google Pixel 8 Pro (Husky), Tensor G3 / Zuma / GS301.

Implementation target:
- Bare-metal U-Boot board support.
- Bare-metal DTS/DTB.
- postmarketOS APKBUILD and device package integration.

Hardware reference:
- `derekross/linux-omamobile`
- `device/husky/NOTES.md`
- `device/husky/UFS-PLAN.md`
- `device/husky/BRINGUP-M1.md`
- `device/husky/ROADMAP.md`

Linux driver code is reference evidence only. Linux userspace and Linux
kernel drivers are not the intended bare-metal implementation.

## Physical DRAM topology

The reference documents six discontiguous physical banks, each 2 GiB:

| Bank | Base | Size |
|---|---:|---:|
| 0 | `0x80000000` | `0x80000000` |
| 1 | `0x880000000` | `0x80000000` |
| 2 | `0x900000000` | `0x80000000` |
| 3 | `0x980000000` | `0x80000000` |
| 4 | `0xA00000000` | `0x80000000` |
| 5 | `0xA80000000` | `0x80000000` |

Total physical DRAM: 12 GiB.

These physical ranges must not be merged into one contiguous region.

**Important:** physical DRAM is not equivalent to allocator-visible RAM.
The Omamobile notes describe 51 reserved-memory children:
30 fixed no-map, 7 fixed mapped, and 14 dynamic pools. Exact reservation
addresses, firmware additions, and ownership must be reconciled before
U-Boot relocation or general-purpose allocations can safely use this map.

The current script adds physical topology constants only. It does not change
`CONFIG_NR_DRAM_BANKS`, `dram_init_banksize()`, `gd->ram_size`, FDT memory
nodes, relocation, or fastboot buffers.

## UFS hardware reference

| Item | Reference value |
|---|---|
| UFS host | `0x13200000` |
| System registers | `0x13020000` |
| I/O coherency register offset | `0x710` |
| I/O coherency mask | `0x3` |
| PMU isolation offset | `0x3ec0` |
| PMU isolation mask | `0x1` |
| Reference clock | 38.4 MHz |
| UniPro mclk | 178 MHz |
| Link | HS-G4 |
| Lanes | 2 |
| Series | B |
| Refclk pin | GPH5-0 |
| Reset pin | GPH5-1 |
| VCC enable | GPP0-1 |

These are hardware facts, not a completed UFS implementation.

Bare-metal implementation still requires:
- Native U-Boot clock and reset control.
- GPIO/pinctrl mux and regulator control.
- Coherency and isolation sequencing.
- UFS PHY/CAL programming and link startup.
- Device, configuration, and unit descriptor discovery.
- Actual LU identification; Linux `/dev/sda` through `/dev/sdd` names
  are enumeration names, not physical UFS LU identifiers.
- Read-only block access and GPT discovery before any write support.

Two retail configurations were observed:
- Samsung 128 GB UFS 3.1.
- Kioxia 256 GB UFS 4.0.

The bare-metal driver must discover the actual device configuration rather
than hardcode one retail variant.

## Existing local integration targets

| File | Required work |
|---|---|
| `bare-metal-zuma.dts` | Reconcile root cell sizes, physical memory nodes, reserved-memory and UFS nodes |
| `u-boot-google-husky/husky.h` | Board constants; avoid duplicate secure-memory definitions |
| `u-boot-google-husky/husky.c` | Six-bank handling only after reservation map is validated |
| `u-boot-google-husky/husky_defconfig` | Correct board, FDT, storage and console options |
| `u-boot-google-husky/APKBUILD` | Build/patch/install real U-Boot artifacts and DTB |
| `u-boot-google-husky/Kconfig` | Verify target integration against selected U-Boot version |
| `u-boot-google-husky/Makefile` | Verify board object integration |
| `u-boot-google-husky/0001-arm-add-google-husky-board.patch` | Verify patch context and upstream applicability |
| `uboothusky.cfg` | Keep board constants synchronized |
| `device-google-husky/APKBUILD` | Package dependencies and generated artifacts |
| `device-google-husky/deviceinfo` | Verify DTB path and boot-image settings |

## Runtime integration gates

1. Import and inspect the authoritative Husky DTS/DTSI and reservation data.
2. Reconcile ABL-inserted reservations, including any firmware-added nodes.
3. Verify every reserved region against all six physical banks and external
   address ranges.
4. Establish allocator-visible RAM ranges without overlapping secure memory,
   firmware, framebuffer, DMA, or dynamic pools.
5. Only then update U-Boot bank count, `dram_init()`,
   `dram_init_banksize()`, FDT fixups, relocation and load buffers.
6. Build the actual DTB from the selected source and verify its output path.
7. Port UFS host, PHY/CAL, clock, reset, pinctrl and regulator support to
   native U-Boot APIs.
8. Validate descriptor discovery and read-only GPT access.
9. Wire the built U-Boot and DTB into APKBUILD/device package installation.
10. Run static checks and build tests before any device testing.

## Omamobile reference pull requests

- PR #13 — Zuma/Husky DT, board and memory reservations:
  https://github.com/derekross/linux-omamobile/pull/13
- PR #49 — Zuma PMU register access:
  https://github.com/derekross/linux-omamobile/pull/49
- PR #50 — Zuma pin controllers:
  https://github.com/derekross/linux-omamobile/pull/50
- PR #51 — Zuma UFS host, PHY and sysreg integration:
  https://github.com/derekross/linux-omamobile/pull/51
- PR #53 — Zuma UFS DT integration:
  https://github.com/derekross/linux-omamobile/pull/53

These PRs are Linux implementation references. Their register descriptions,
hardware sequencing and DT data must be translated and verified for the
selected bare-metal U-Boot source version.

## Current pass result

This pass:
- Adds physical DRAM topology constants to the two local board headers.
- Adds UFS platform reference constants.
- Removes duplicate secure-memory macro definitions.
- Creates this port-status and implementation plan.
- Preserves existing runtime memory configuration and device settings.

This pass does not:
- Implement DRAM training.
- Implement a native UFS driver.
- Generate a DTB.
- Change boot behavior.
- Enable writes to UFS.
