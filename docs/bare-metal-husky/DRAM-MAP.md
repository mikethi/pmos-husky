# Husky / Zuma bare-metal DRAM map

Status: hardware map transcribed from Omamobile Husky notes.
Implementation target: native bare-metal U-Boot.

## Physical DRAM banks

Six discontiguous banks, 2 GiB each, 12 GiB total.

| Bank | Base | Size | End (exclusive) |
|---:|---:|---:|---:|
| 0 | `0x80000000` | `0x80000000` | `0x100000000` |
| 1 | `0x880000000` | `0x80000000` | `0x900000000` |
| 2 | `0x900000000` | `0x80000000` | `0x980000000` |
| 3 | `0x980000000` | `0x80000000` | `0xA00000000` |
| 4 | `0xA00000000` | `0x80000000` | `0xA80000000` |
| 5 | `0xA80000000` | `0x80000000` | `0xB00000000` |

These are six separate physical ranges. Do not collapse them into one
contiguous memory region.

## Reserved memory

Omamobile NOTES records 51 `reserved-memory` children:
- 30 fixed regions with `no-map`
- 7 fixed regions without `no-map`
- 14 dynamic pools

Reservations include firmware-owned GSA, TPU, AoC, xHCI DMA, ABL,
bootloader log, ramoops, secure log and related regions.

The exact `reg` values, alignment, ownership and overlap constraints must
be copied from the current authoritative Husky DTS and reconciled with
firmware-inserted reservations. Do not invent addresses or sizes.

`debug_kinfo_reserved` may be inserted by ABL. Preserve and account for
firmware-provided reservations rather than replacing them.

The framebuffer is separately identified at `0xfac00000`, format
`a8r8g8b8`, resolution 1344x2992. It is a carve-out, not a seventh
physical DRAM bank.

## Bare-metal implementation requirements

1. Register all six banks in native U-Boot DRAM discovery/init.
2. Preserve fixed and dynamic reserved-memory ownership.
3. Ensure allocator, relocation, stack, malloc, FDT, framebuffer and DMA
   ranges do not overlap reserved regions.
4. Respect 64-bit address and size cells.
5. Validate the final flattened device tree, not only the DTS source.
6. Compare runtime memory discovery against the six documented banks.
