# CEWL — Custom Windows CE Launcher

This folder contains the initial source and notes for the Navman Drive Duo 2.0 custom shell work discussed in ChatGPT.

## Target

- Visual Studio 2008
- Windows Mobile 6 Professional SDK
- ARMV4I
- Windows CE / Windows Mobile APIs

## Files

- `navmanshell.cpp` — native fullscreen touchscreen menu prototype.
- `boot-config-example.ini` — the relevant original startup-process configuration supplied in the conversation, retained as a reference only.

## Build

1. Create/open a Visual C++ Smart Device project in Visual Studio 2008.
2. Select **Windows Mobile 6 Professional SDK (ARMV4I)**.
3. Add `navmanshell.cpp` to the project.
4. Build → **Rebuild Solution**.
5. Copy the resulting `navmanshell.exe` to the device and run it manually for testing.

## Current prototype behaviour

The menu displays GPS Navigation, Dash Camera, Bluetooth, File Explorer, Settings and Exit. The first five entries currently show a message box rather than launching programs; this keeps the first test safe until the exact device paths and executable locations are confirmed. Exit closes the shell.

The shell does not replace or modify `SmartST_CE.exe`. Test it manually before changing any boot/startup configuration.

## Boot-chain notes

The conversation described the VIDEO SD boot path as:

```
\SDMMC\HANNA_DTS5028E\
  Auto.exe
  Auto.exe.id
  Auto.mscr
  MortScript.exe
  MioPocket\
```

The reported “MioPocket not found” message means the launcher is looking for the expected folder. This folder structure is recorded for reference; this repository does not include proprietary MioPocket or MortScript binaries.

## Important

This is a starter source snapshot based on the code and details recoverable from the conversation context. The earlier full source text was not available verbatim, so `navmanshell.cpp` is a clean, Windows CE-compatible reconstruction of the described prototype rather than a byte-for-byte copy of the previous response.