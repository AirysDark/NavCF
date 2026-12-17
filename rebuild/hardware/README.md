# Navman DRIVE DUO 2.0 — Hardware and Storage Notes

## Device identity

- **Product:** Navman DRIVE DUO 2.0
- **SKU:** `AA0072006`
- **Repository:** [AirysDark/NavCF](https://github.com/AirysDark/NavCF)
- **Purpose:** Preserve and investigate the original software before developing an Android remote-control service or considering OS changes.

## Board identifiers observed in user-provided photographs

- **PCB:** `316N53800008`
- **PWA:** `411N53800031`

These are transcribed from the board silkscreen. Their exact manufacturer meaning and hardware-revision mapping have not yet been verified.

## Storage-chip markings observed

The photographed large IC is held under a metal retaining clip. The user supplied these markings:

- `Kingston`
- `2400602-002.A0OG-A`
- `1920`
- `3456019`
- `EMMC08G-T227`
- `3450206.05`
- `TAIWAN`

### Preliminary interpretation

- `EMMC08G-T227` appears consistent with a Kingston 8 GB eMMC storage device.
- This identification is preliminary; obtain a clear full-part-number photograph or authoritative datasheet before relying on the exact component variant.
- The photographed chip is likely storage, not necessarily the main CPU. The processor/SoC has not been identified.
- The other markings may be production or traceability codes; their meanings are not confirmed.

## SD-card boot dependency reported by the owner

The owner reports that the device will not boot when its SD card is removed. This is important evidence that the card participates in the boot process, but it does **not** prove that the entire Windows CE OS is stored on the card.

Possible arrangements include:
1. Boot-critical files or an OS image on the SD card, with other components in onboard flash.
2. An OS in onboard eMMC that depends on SD-card startup files or required system/application files.
3. A split layout with boot, OS, navigation application, and data distributed between the card and onboard storage.

The actual layout remains unknown until the card and, if safely accessible, onboard storage are examined.

## Current facts versus unknowns

### Observed/reported

- Product SKU: `AA0072006`.
- PCB silkscreen: `316N53800008`.
- PWA silkscreen: `411N53800031`.
- Storage-chip markings listed above.
- The device reportedly does not boot with the SD card removed.

### Not yet verified

- Exact CPU/SoC model and instruction-set architecture.
- Exact Windows CE version/build on this physical unit.
- Whether the OS image itself is on the SD card, eMMC, or split between them.
- SD-card partition table, filesystem, capacity, and complete file inventory.
- Whether a recovery/ROM image exists on the card.
- A verified official firmware download for this exact SKU and board revision.
- A tested recovery procedure.

## Safe acquisition plan

1. **Do not modify or format the original SD card.** Cancel any Android prompt to format or repair it.
2. If possible, make a **sector-by-sector image** of the entire card, not only a file copy. Preserve the original card as a read-only source after imaging.
3. Record card capacity, partition layout, filesystem types, file listing, file sizes, hidden files, and a SHA-256 checksum of the image.
4. Search the image/file inventory for startup scripts, boot files, OS images, and navigation binaries. Examples to note if present include `Auto.exe`, `Auto.mscr`, `MortScript.exe`, and `SmartST_CE.exe`; their presence alone does not establish that a file is an OS image.
5. Back up accessible files before interpreting or testing them. Keep an untouched original image and a second working copy.
6. Do not flash or replace firmware until the exact image format, hardware compatibility, and recovery method are established.
7. Investigate eMMC readout only after the SD-card evidence is preserved. Direct eMMC access may require specialist hardware and carries a risk of damaging the board or data.

## Evidence log

| Evidence | Status |
|---|---|
| Product SKU and board-number photographs | Supplied in this project conversation |
| Storage-chip markings | Transcribed from user-provided photograph/text |
| SD-card image | Not yet supplied |
| SD-card SHA-256 | Not yet available |
| CPU/SoC identification | Pending |
| Verified original OS/ROM image | Not found yet |
| Verified exact-SKU firmware download | Not confirmed |

## Next action

Start with the SD card: provide a root-directory listing or a complete card image and its SHA-256 checksum. Analyse that evidence before making any changes to the card or device.

**Important:** This document records evidence and working hypotheses. It does not claim that an original OS image or verified firmware has been acquired.
