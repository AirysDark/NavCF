# Navman DRIVE DUO 2.0 Rebuild Project

This folder tracks investigation and development work for the Navman DRIVE DUO 2.0, SKU `AA0072006`, with the goal of preserving its original software and investigating a separate Android-based remote-control solution.

> **Status:** Research and evidence collection. No verified original OS/ROM image has been acquired yet. Do not flash or overwrite device storage until a verified backup and recovery path exist.

## Device and hardware evidence

- Product: Navman DRIVE DUO 2.0
- SKU: `AA0072006`
- PCB marking: `316N53800008`
- PWA marking: `411N53800031`
- Storage chip markings supplied from a photograph include `Kingston` and `EMMC08G-T227`; likely 8 GB eMMC, but the exact component variant should be verified against authoritative documentation.
- Owner reports the device does not boot when its SD card is removed. This indicates an SD-card boot dependency, but does not prove the entire Windows CE image is stored on the card.

See [hardware notes](hardware/README.md) for observations, uncertainties, and evidence-preservation guidance.

## Folder guide

| Path | Purpose |
|---|---|
| [`ROADMAP.md`](ROADMAP.md) | Project phases and implementation plan |
| [`original-os/`](original-os/) | OS/ROM acquisition notes and device-information template |
| [`hardware/README.md`](hardware/README.md) | Board identifiers, storage markings, and hardware hypotheses |
| [`evidence/`](evidence/) | Evidence handling and sanitization guidance |
| [`remote-service/`](remote-service/) | Design notes for a device-side remote-control service |
| [`android-controller/`](android-controller/) | Design notes for the Android controller |

## Current priorities

1. Preserve the original SD card and make a complete sector-by-sector image if possible.
2. Record the card capacity, partition table, filesystem types, file listing, file sizes, and SHA-256 checksum.
3. Inspect boot/startup files and identify any possible OS or recovery image without changing the original.
4. Identify the main CPU/SoC and confirm the Windows CE version/build from device evidence.
5. Establish a verified backup and recovery method before any write or firmware operation.
6. Build and test the remote-control service separately from the original launcher; only consider OS/ROM modification if application-level work proves insufficient.

## Evidence rules

- Label facts, owner observations, and hypotheses separately.
- Never describe reconstructed launcher code as original vendor firmware.
- Do not commit proprietary firmware, personal navigation data, serial numbers, or sensitive logs unless their inclusion is appropriate and permitted.
- Keep an untouched backup and checksum before examining or transforming copies.
- Treat file extensions as clues, not proof that a file is a valid boot image.
- Avoid flashing images unless exact hardware compatibility and recovery are established.

## What is still unknown

- Exact CPU/SoC and instruction-set architecture.
- Exact OS version/build on this physical unit.
- Whether the OS image resides on the SD card, onboard eMMC, or both.
- SD-card partition layout and contents.
- Availability of a verified official firmware image for this exact SKU and board revision.

## Next action

Start with a read-only inventory or full image of the original SD card. Add the resulting file listing, partition details, checksum, and analysis to the evidence notes before making any changes to the device.
