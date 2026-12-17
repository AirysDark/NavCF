# Original Navman OS / Firmware Backup

**No original OS image or ROM dump is currently included in this directory.**

The NavCF repository currently contains CEWL launcher source/project files and its build workflow, not a verified device firmware image. Do not rename a CEWL executable, SDK/sysroot, or third-party file and treat it as the original OS.

## Required before adding a backup

- Confirm the exact Navman model and hardware revision from the device label.
- Acquire the backup from the actual device or an authoritative source that explicitly matches the model and revision.
- Preserve the acquired bytes unchanged. Do not patch, repack, or flash the only copy.
- Record acquisition method, date, device OS/build, image type, size, and SHA-256 checksum in a manifest.
- Keep a second copy offline.
- Do not commit personal data, credentials, navigation history, map databases, or license keys. If the dump includes these, store it privately and separate them before sharing any sanitized artifacts.

## Expected contents (only when actually acquired)

Examples of possible artifacts, depending on the device and its supported extraction method:

- Original firmware/ROM image
- Bootloader or recovery image, if separately available and applicable
- Device registry/configuration export, sanitized
- Original startup configuration backup, sanitized
- Checksums and acquisition notes

These are expected categories, not files known to exist or be compatible with this Navman.

See [../ROADMAP.md](../ROADMAP.md) for the rebuild plan.
