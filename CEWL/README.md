# CEWL — Custom Windows CE Launcher

CEWL is the custom fullscreen menu prototype for the Navman Drive Duo 2.0.

## Target

- Windows Mobile 6 Professional / Windows CE 5.2
- ARMV4I-compatible ARM target
- Native C++ and Windows CE APIs

## Files

- `navmanshell.cpp` — native touchscreen menu prototype.
- `CMakeLists.txt` — cross-platform build definition.
- `CEWL.sln` and `navmanshell.vcproj` — original Visual Studio 2008 project files for local legacy builds.
- `boot-config-example.ini` — startup configuration reference.

## GitHub Actions build

The `CEWL` workflow now uses a GitHub-hosted **Ubuntu 24.04** runner and the open-source [Hedy88/ce-toolchain](https://github.com/Hedy88/ce-toolchain) project. It no longer needs the `CEWL_TOOLCHAIN_URL` or `CEWL_TOOLCHAIN_SHA256` secrets, Visual Studio 2008, or a self-hosted runner.

The workflow installs Linux build dependencies, builds the ARM Windows CE cross-compiler, installs the `wm6-professional-arm` sysroot, then builds Debug and Release executables using CMake. The toolchain obtains and checksum-verifies the required Microsoft SDK components at build time rather than storing them in this repository. The first run may take a while because it compiles GCC and its supporting tools.

When the workflow succeeds, open the GitHub Actions run and download the `CEWL-WindowsMobile6-ARMV4I` artifact. It should contain `navmanshell.exe` for Debug and Release.

The workflow change has been committed, but **the new cross-compilation workflow has not yet been confirmed by a successful run**. Check the Actions logs for any source compatibility or toolchain issues.

## Local build using the open-source toolchain

On Debian/Ubuntu, install the dependencies listed in the toolchain's README, then run:

```bash
git clone https://github.com/Hedy88/ce-toolchain.git
cd ce-toolchain
python3 -m pip install --user -e '.[dev]'
ce-toolchain build-toolchain
ce-toolchain install-sysroot wm6-professional-arm
source ./setup-env.sh
cmake -S /path/to/NavCF/CEWL -B /tmp/cewl-build -DCMAKE_BUILD_TYPE=Release
cmake --build /tmp/cewl-build
```

See the [toolchain documentation](https://github.com/Hedy88/ce-toolchain) for dependencies and troubleshooting. The original Visual Studio 2008 solution remains available as an alternative.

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

This is recorded as a reference only; this repository does not include proprietary MioPocket or MortScript binaries.

## Important

This is a starter source snapshot based on the details recoverable from the conversation context. `navmanshell.cpp` is a clean Windows CE-compatible reconstruction of the described prototype, not a byte-for-byte copy of an earlier response.
