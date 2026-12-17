# NavCF Rebuild & Update Roadmap

**Status:** Planning / device identification required  
**Target:** Navman Drive Duo 2.0, Windows Mobile 6 Professional / Windows CE 5.2, ARMV4I (as documented by the existing CEWL project; verify against the physical unit).  
**Goal:** Preserve the original device functionality while extending the custom launcher toward authenticated Android remote touchscreen control over Wi-Fi when supported.

## Important status notes

- This folder does **not** currently contain an original OS image, ROM dump, bootloader, vendor firmware, or device-specific recovery image. These files were not present in the NavCF repository when this roadmap was added.
- Do not treat CEWL source code or its build output as an original OS backup.
- Obtain a lawful, device-specific backup from the actual Navman before any firmware/ROM modification. Record the exact model, hardware revision, OS build, dump method, date, and checksums.
- Never flash an image until its device compatibility and recovery procedure are established. Prefer running the remote service as a separate executable before considering OS-image changes.

## Phase 0 — Preserve and inventory

1. Photograph the front, rear label, connectors, and any model/serial/model-code markings (redact serial numbers from public documentation).
2. Record OS version/build, CPU architecture, display resolution/orientation, RAM, storage layout, touch calibration, and available network interfaces.
3. Back up user data and original startup configuration to a safe offline location.
4. Collect only files actually present on the device. Keep unmodified originals read-only in `original-os/`; do not commit personal data, credentials, navigation history, maps, or license keys.
5. Generate SHA-256 checksums and a manifest for each acquired image/file. Keep a second backup outside GitHub.

**Exit criteria:** Model and platform confirmed; recoverable backup exists; manifest and recovery notes recorded.

## Phase 1 — Baseline CEWL build

1. Review `../CEWL/` source, Visual Studio 2008 project, CMake configuration, and GitHub Actions workflow.
2. Run the existing workflow and retain logs/artifacts for Debug and Release.
3. Confirm the executable architecture and test CEWL manually on the device without replacing `SmartST_CE.exe` or changing startup configuration.
4. Record current known limitations and test results.

**Exit criteria:** Reproducible build and documented manual launch/exit test.

## Phase 2 — Network feasibility

1. Confirm whether the exact device has Wi-Fi hardware and a working Windows CE driver; do not assume Wi-Fi exists.
2. Check available Winsock version, network configuration tools, and whether the device can join a private local network.
3. If Wi-Fi is unavailable, evaluate Bluetooth or USB networking based on actual hardware and driver support.
4. Document the chosen transport, addressing method, and recovery if the connection drops.

**Exit criteria:** A supported transport is demonstrated without changing the ROM.

## Phase 3 — Remote-service prototype

1. Add a separate native Windows CE executable; keep it independent of the launcher UI.
2. Begin with a read-only health/status handshake and explicit protocol version.
3. Add pairing/authentication, request validation, bounded message sizes, timeouts, and rate limits before enabling input.
4. Restrict service access to the intended local network; do not expose an unauthenticated remote shell or arbitrary command execution.
5. Test disconnects, malformed requests, duplicate messages, and service crashes.

**Exit criteria:** Authenticated Android-to-device connection with harmless status request.

## Phase 4 — Touch control

1. Establish screen dimensions, orientation, coordinate mapping, and touch input API availability.
2. Implement pointer down/move/up events using supported Windows CE APIs; do not assume desktop Windows input injection APIs are available.
3. Enforce screen bounds and guarantee pointer-up/cancel on disconnect or timeout.
4. Test only on a stationary device first, with a local way to regain control.

**Exit criteria:** Reliable tap, drag, and release with no stuck-touch condition.

## Phase 5 — Android controller and optional screen streaming

1. Build a minimal Android controller with manual IP entry / discovery, pairing, connection status, and a disconnect control.
2. Implement touch forwarding and coordinate scaling.
3. Investigate screenshot/frame capture separately. Hardware overlays, vendor graphics paths, performance, and memory may limit screen mirroring.
4. Add frame streaming only after input control is stable and device resource use is measured.

**Exit criteria:** Stable remote input; screen mirroring documented as supported, unsupported, or deferred based on evidence.

## Phase 6 — Startup integration and ROM decision

1. Test the service launched manually from writable storage first.
2. Add optional startup launch only after repeated successful tests and a documented rollback.
3. Modify the OS image only if a required capability cannot be delivered as an application-level change.
4. Verify recovery/restore procedure on the exact model before any flash attempt.

**Exit criteria:** Reversible deployment, preserved original navigation, and a tested recovery path.

## Suggested repository layout

```
rebuild/
  ROADMAP.md
  original-os/
    README.md
    manifest.sha256          # create only after real files are acquired
    device-info-template.md
  evidence/
    README.md                # test notes, sanitized logs, hardware photos
  remote-service/
    README.md                # implementation notes when work begins
  android-controller/
    README.md                # implementation notes when work begins
```

## Current next actions

- [ ] Confirm the physical model from the rear label.
- [ ] Acquire a device-specific original OS/firmware backup using an appropriate, documented method.
- [ ] Put the backup in `original-os/` only after verifying it belongs to this exact model and is safe to store.
- [ ] Add SHA-256 hashes and a manifest; keep another copy offline.
- [ ] Run and review the existing CEWL GitHub Actions workflow.
- [ ] Determine network hardware/driver support before implementing Wi-Fi code.

## Decision rule

Prefer the least invasive change that achieves the goal: **application-level service first, launcher integration second, OS/ROM modification last**.
