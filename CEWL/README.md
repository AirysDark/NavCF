# CEWL — Custom Windows CE Launcher

This folder contains the initial source and notes for the Navman Drive Duo 2.0 custom shell work discussed in ChatGPT.

## Target

- Visual Studio 2008 native C++ toolchain
- Windows Mobile 6 Professional SDK
- ARMV4I
- Windows CE / Windows Mobile APIs

## Files

- `navmanshell.cpp` — native fullscreen touchscreen menu prototype.
- `boot-config-example.ini` — startup-process configuration reference.
- `CEWL.sln` and `navmanshell.vcproj` — Visual Studio 2008 solution and project.

## GitHub Actions build

The `CEWL` workflow now runs on a GitHub-hosted `windows-2022` runner. It does not require a permanently running self-hosted runner, but the legacy compiler and SDK are **not preinstalled** on standard GitHub-hosted runners.

To enable the build, configure these repository Actions secrets:

- `CEWL_TOOLCHAIN_URL` — HTTPS URL to a privately hosted ZIP of a prepared, usable Visual Studio 2008 installation tree with the Windows Mobile 6 Professional SDK and ARMV4I support.
- `CEWL_TOOLCHAIN_SHA256` — SHA-256 checksum of that ZIP, used to verify the downloaded archive.

The archive must preserve the installed toolchain's directory structure and contain `devenv.com`. It must include the SDK files required by the project. The workflow downloads it to the ephemeral runner, verifies the checksum, extracts it, then attempts Debug and Release ARMV4I builds and uploads executables/logs.

**Licensing:** Do not put Microsoft Visual Studio or SDK installation files in a public repository or redistribute them unless your licence permits it. Use a private, access-controlled source and ensure the toolchain archive can legally be used in this way. A plain SDK installer or an unconfigured installer bundle is not the same as a prepared toolchain tree and will not work with this workflow as written.

The workflow change has not yet been verified by a successful build. The first run will need the two secrets and a valid prepared toolchain archive; otherwise it will stop with a diagnostic message.

## Local build

1. Open `CEWL.sln` in Visual Studio 2008.
2. Select **Windows Mobile 6 Professional SDK (ARMV4I)**.
3. Build → **Rebuild Solution**.
4. Copy the resulting `navmanshell.exe` to the device and run it manually for testing.

## Current prototype behaviour

The menu displays GPS Navigation, Dash Camera, Bluetooth, File Explorer, Settings and Exit. The first five entries currently show a message box rather than launching programs; this keeps the first test safe until the exact device paths and executable locations are confirmed. Exit closes the shell.

The shell does not replace or modify `SmartST_CE.exe`. Test it manually before changing any boot/startup configuration.

## Boot-chain notes

The conversation described the VIDEO SD boot path as:

```
\\SDMMC\\HANNA_DTS5028E\\
  Auto.exe
  Auto.exe.id
  Auto.mscr
  MortScript.exe
  MioPocket\\
```

The reported “MioPocket not found” message means the launcher is looking for the expected folder. This repository does not include proprietary MioPocket or MortScript binaries.

## Important

This is a starter source snapshot based on the code and details recoverable from the conversation context. The earlier full source text was not available verbatim, so `navmanshell.cpp` is a clean Windows CE-compatible reconstruction of the described prototype rather than a byte-for-byte copy of the previous response.
