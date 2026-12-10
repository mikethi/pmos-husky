# Husky U-Boot board integration

This package provides a board-specific memory-map implementation for the
Google Pixel 8 Pro (Husky), Tensor G3 / Zuma.

## Included files

| File | Destination | Purpose |
|---|---|---|
| `husky.h` | `include/configs/husky.h` | Board constants and boot command |
| `husky_defconfig` | `configs/husky_defconfig` | U-Boot target configuration |
| `husky.c` | `board/google/husky/husky.c` | DRAM bank setup and kernel FDT fixup |
| `Kconfig` | `board/google/husky/Kconfig` | Board target and vendor configuration |
| `Makefile` | `board/google/husky/Makefile` | Board object selection |
| `0001-arm-add-google-husky-board.patch` | upstream `arch/arm/Kconfig` patch | Registers the board Kconfig |

## Memory map

The repository's canonical normalized hardware description is
`bare-metal-zuma.dts`. It describes 2 GiB beginning at `0x80000000`.

| Region | Start | Size | End |
|---|---:|---:|---:|
| Usable DRAM bank 0 | `0x80000000` | `0x08800000` (136 MiB) | `0x88800000` |
| Secure/firmware carve-out | `0x88800000` | `0x0A000000` (160 MiB) | `0x92800000` |
| Usable DRAM bank 1 | `0x92800000` | `0x6D800000` (1752 MiB) | `0x100000000` |

Total usable RAM reported to U-Boot: 1888 MiB.

The 160 MiB carve-out size is the arithmetic interval between the documented
base and endpoint. The exact ABL runtime size has not yet been independently
confirmed. Do not treat this arithmetic as proof that the whole interval is
one indivisible TZ reservation.

The existing ECT reservation at `0x90000000` lies inside the excluded
interval. It remains represented in the DTS reserved-memory node.

## Apply to an upstream U-Boot source tree

From the root of an upstream U-Boot checkout:

```sh
mkdir -p board/google/husky

cp /usr/share/u-boot-google-husky/include/configs/husky.h \
   include/configs/husky.h

cp /usr/share/u-boot-google-husky/configs/husky_defconfig \
   configs/husky_defconfig

cp /usr/share/u-boot-google-husky/board/google/husky/* \
   board/google/husky/

patch -p1 < \
   /usr/share/u-boot-google-husky/patches/0001-arm-add-google-husky-board.patch

make CROSS_COMPILE=aarch64-linux-gnu- husky_defconfig
make CROSS_COMPILE=aarch64-linux-gnu- -j"$(nproc)"
```

The build requires the normal U-Boot host dependencies and an AArch64
cross-compiler. The patch is intended for the upstream `arch/arm/Kconfig`
layout inspected when this package was prepared; verify patch applicability
against the exact U-Boot revision being built.

## What this implementation does

- Reports two usable DRAM banks to U-Boot.
- Excludes `0x88800000-0x92800000` from U-Boot's ordinary DRAM banks.
- Enables relocation to the topmost usable bank.
- Fixes the kernel FDT `/memory` node to expose the same two banks.
- Moves the Fastboot staging buffer to `0x93000000`, wholly within bank 1.

## What it does not do

This is a memory-map and handoff implementation, not complete Husky hardware
bring-up. `dram_init()` assumes an earlier boot stage has already initialized
the LPDDR controller and made the canonical 2 GiB address range usable.

It does not implement Tensor G3 LPDDR training, clock/power initialization,
UART driver support, UFS initialization, USB controller bring-up, or a
verified Android boot chain. A successful compile is not evidence that the
binary can boot on physical hardware.

Do not flash or install an experimental build without separate validation
of the firmware handoff, runtime DRAM map, and rollback/boot-chain constraints.
