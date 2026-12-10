# Bare-metal Husky settings transfer plan

## Objective

Transfer the documented Omamobile Husky hardware findings into the
native bare-metal U-Boot / postmarketOS device integration.

Linux Omamobile is a reference implementation and evidence source.
Do not substitute Linux drivers or userspace services for bare-metal
board support.

## Target integration points

| Area | Locate and update |
|---|---|
| Package recipe | Husky U-Boot `APKBUILD`: build dependencies, source inputs, board config, DTS/DTB build and installation |
| DTS/DTSI | Native Husky U-Boot device tree: six DRAM banks, exact reserved-memory regions, framebuffer and hardware nodes |
| DTB | Generated from the selected native DTS; verify installed DTB matches the build |
| Board code | Native Husky/Zuma board init and DRAM initialization |
| Kconfig/defconfig | Board selection, memory, FDT, UFS host, SCSI and block support |
| Device configuration | Device identity, boot artifact paths, package dependencies and boot flow |
| Notes | DRAM map, reservation ownership, UFS hardware facts and evidence references |
| Plan | Implementation milestones, validation and unresolved facts |

## Milestones

### M0 — source audit
- Identify the actual APKBUILD, DTS/DTSI, defconfig, board code and
  device configuration files.
- Record current Git HEAD and dirty files.
- Preserve existing work; do not replace files wholesale.

### M1 — memory map
- Implement six 2-GiB DRAM banks.
- Reconcile every fixed and dynamic reservation against authoritative DTS.
- Account for ABL-inserted reservations and framebuffer.
- Validate final DTB and memory allocator boundaries.

### M2 — native UFS platform
- Implement Zuma-specific clocks, reset, pinctrl, regulator, isolation,
  coherency, PHY/CAL and host setup in U-Boot.
- Do not port Linux runtime power-management behavior as a prerequisite
  for initial read-only boot storage.

### M3 — LU and block discovery
- Query descriptors and discover actual LU identifiers.
- Expose user, boot and device-information LUs separately.
- Add read-only block and GPT discovery.

### M4 — package integration
- Ensure APKBUILD builds and installs the correct board binary and DTB.
- Ensure device configuration references the exact installed artifacts.
- Verify package contents and hashes.

### M5 — validation
- Static DTS checks and DTB inspection.
- U-Boot configuration/build checks.
- Read-only UFS enumeration and GPT checks on hardware.
- DRAM/reservation/DMA overlap checks.

## Acceptance criteria

- Six physical banks are represented without merging gaps.
- No firmware-owned reservation is silently dropped.
- No seventh DRAM bank is inferred from the framebuffer.
- UFS LU IDs come from descriptors, not Linux device names.
- Initial storage path cannot write or erase.
- APKBUILD installs the exact DTB generated for the Husky board.
- Documentation distinguishes confirmed facts from hypotheses and
  hardware-validation requirements.
