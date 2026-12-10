# Husky / Zuma UFS bare-metal plan

Implementation target: native U-Boot. Linux is a hardware/reference
source only, not the implementation destination.

## Hardware evidence

| Item | Reference |
|---|---|
| UFS host | `0x13200000` |
| System registers | `0x13020000` |
| Reference clock | 38.4 MHz |
| UniPro mclk | 178 MHz |
| Link | HS-G4, two lanes, Series B |
| IO coherency | sysreg offset `0x710`, mask `0x3` |
| PMU isolation | `0x3ec0`, mask `0x1` |
| Reference clock pin | `gph5-0` |
| Reset pin | `gph5-1` |
| VCC enable | `gpp0-1` |

ABL leaves UFS powered down in the observed configuration. Bare-metal
initialization must establish pinmux, regulator state, clocks, reset,
isolation/coherency, PHY/CAL and link startup.

## Logical units

Two tested retail configurations (Samsung 128 GB UFS 3.1 and Kioxia
256 GB UFS 4.0) expose four Linux block devices:

| Linux enumeration | Observed role | Partition count |
|---|---|---:|
| `/dev/sda` | User LU, GPT | 34 |
| `/dev/sdb` | Boot LU | 12 |
| `/dev/sdc` | Second boot LU | 12 |
| `/dev/sdd` | Device-information/manufacturing LU | 4 |

These Linux device names are not physical UFS LU IDs. Do not hardcode
them as LU identifiers. Query device, configuration and unit descriptors
and derive the actual enabled LU IDs, capacities, block sizes and boot-LU
configuration.

Boot LU partitions observed include `bl1`, `pbl`, `bl2`, `dram_train`,
`abl`, `bl31`, `tzsw`, `gsa`, `gsa_bl1`, `ldfw`, `dpm` and `gcf`.

The device-information LU includes `devinfo`, `pinfo`, `blenv` and
`mfg_data`.

## Native implementation sequence

1. Add Zuma UFS platform description and register definitions.
2. Implement clock, reset, pinctrl, regulator, PMU isolation and
   coherency setup.
3. Implement host controller and PHY/CAL initialization.
4. Establish UniPro link and negotiate the supported mode.
5. Query descriptors; enumerate actual LU IDs and boot-LU configuration.
6. Expose each LU through U-Boot's SCSI/block layer.
7. Discover GPT independently on each appropriate LU.
8. Keep initial block access read-only; disable write, erase and format
   paths for the initial bring-up.
9. Validate both known UFS vendor configurations.

Linux `/dev/sda`-style names and the Linux storage write allowlist are
evidence only, not a bare-metal security boundary.

## Hardware validation still required

- Confirm exact descriptor-derived LU IDs and capacities on target.
- Confirm power-on and reset sequencing.
- Confirm PHY/CAL settings for both UFS vendor configurations.
- Confirm DMA addressability and coherency against DRAM reservations.
- Confirm boot-LU read behavior and GPT interpretation.
