# Omamobile hardware reference pull requests

These merged Linux PRs are source evidence for the bare-metal port.
They are not the implementation destination.

| PR | Reference subject | Bare-metal relevance |
|---|---|---|
| [#13](https://github.com/derekross/linux-omamobile/pull/13) | Zuma/Husky device tree, board and memory reservations | DRAM map, reservations, board identity |
| [#49](https://github.com/derekross/linux-omamobile/pull/49) | Zuma PMU register access | Isolation and power-domain evidence |
| [#50](https://github.com/derekross/linux-omamobile/pull/50) | Zuma pin controllers | UFS reset, reference clock and power-enable pins |
| [#51](https://github.com/derekross/linux-omamobile/pull/51) | Zuma UFS host, PHY and sysreg integration | Host, PHY/CAL, sysreg and coherency evidence |
| [#53](https://github.com/derekross/linux-omamobile/pull/53) | Zuma UFS device-tree integration | UFS resource and platform description |

## Project source documents

- `device/husky/NOTES.md`
- `device/husky/UFS-PLAN.md`
- `device/husky/BRINGUP-M1.md`
- `device/husky/ROADMAP.md`

Source repository: `https://github.com/derekross/linux-omamobile`

## Evidence handling

Before copying register values or reservation addresses into native
U-Boot code, verify them against the relevant merged PR and current
Husky DTS. Keep Linux-specific API details out of bare-metal code.
