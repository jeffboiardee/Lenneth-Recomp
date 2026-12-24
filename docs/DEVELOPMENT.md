# Valkyrie Profile: Lenneth — Multi-Platform Android Static Recompilation Workspace

A Visual Studio Code workspace template preconfigured for **GitHub Copilot** and **Claude Code** to extract, analyze, lift, and byte-match an owned Android copy of **Valkyrie Profile: Lenneth** across **5 target platforms**:
1. **macOS Apple Silicon** (`macos-arm64` — M1/M2/M3/M4, ANGLE -> Metal)
2. **Windows x86_64** (`windows-x64` — ANGLE -> Direct3D 11)
3. **Windows ARM64** (`windows-arm64` — ANGLE -> Direct3D 11)
4. **Linux x86_64** (`linux-x64` — ANGLE / EGL + OpenGL ES 2.0)
5. **Linux ARM64** (`linux-arm64` — AArch64, ANGLE / EGL + OpenGL ES 2.0)

---

## 1. Host Prerequisites by OS

### macOS (Apple Silicon M-series)
```bash
brew install android-platform-tools jadx ghidra binutils llvm cmake ninja sdl2 angle
```
*Note: Install **OrbStack** or **Docker Desktop** to run legacy Linux Android NDK toolchains for byte matching.*

### Windows 11 (x64)
1. Install [MSYS2](https://www.msys2.org/) (default folder `C:\msys64`; set `MSYS2_ROOT` if it is elsewhere).
2. In the **MSYS2 CLANG64** shell:
```bash
pacman -S --needed mingw-w64-clang-x86_64-{clang,lld,llvm,libc++,cmake,ninja,pkgconf,python,SDL2,zlib,libpng,ffmpeg}
```
3. Build and run, in PowerShell from this folder:
```powershell
powershell -ExecutionPolicy Bypass -File play.ps1
```
ANGLE (Direct3D 11) is downloaded into `native_port/build/win-deps` on the first build. The game needs `extracted/` and `build/data/`, as on the other hosts.

The lifted code assumes a 64-bit `long` and the ARM64 calling convention, and Windows has neither, so the build compiles a translated copy of the sources (`native_port/win/translate_sources.py`) with adapters for indirect calls (`native_port/win/lift_abi.h`). Edit the originals, never the copy in `native_port/build/windows-x64/translated`.

For the analysis tools: `winget install Google.PlatformTools Skylot.jadx LLVM.LLVM`. Windows on ARM64 has no preset yet.

### Linux (x86_64 & ARM64 — Debian/Ubuntu)
```bash
sudo apt update && sudo apt install -y adb jadx binutils llvm cmake ninja-build python3 libsdl2-dev libegl-dev libgles2-mesa-dev
```
*(Optional: build or install Google ANGLE on Linux if you want identical ANGLE shader translation behavior across all 5 targets.)*

---

## 2. Android Emulator Debug Quick Start
This workspace includes a project-local script to start an Android emulator in debug mode for live attach work.

```bash
# From the project root
npm run emulator:debug
```

Required environment:
- `ANDROID_HOME` or `ANDROID_SDK_ROOT` pointing to the Android SDK
- an installed emulator image such as `sdk_gphone64_arm64`
- `EMULATOR_AVD` optionally set to the AVD name you want to launch
- `EMULATOR_PORT` optionally set to the port you want the emulator to expose (default: `5554`)

For details on the required SDK files, environment values, debug workflow, and the physical-device vs. userdebug emulator setup, see [EMULATOR_DEBUG_SETUP.md](./EMULATOR_DEBUG_SETUP.md).

---

## 3. Building the 5 Native Targets (`./native_port/`)
This workspace includes a starter `native_port/CMakeLists.txt` and `native_port/CMakePresets.json` configured for all five targets:
- `cmake --preset macos-arm64 && cmake --build --preset macos-arm64`
- `powershell -ExecutionPolicy Bypass -File play.ps1 -BuildOnly` (Windows x64: fetches ANGLE, then uses the `windows-x64` preset)
- `cmake --preset linux-x64 && cmake --build --preset linux-x64`
- `cmake --preset linux-arm64 && cmake --build --preset linux-arm64`

---

## 4. Valkyrie Profile: Lenneth Technical Notes
- **Square Enix Release (2018):** Package ID `com.square_enix.android_googleplay.ValkyrieProfilew` (Western) or `com.square_enix.android_googleplay.ValkyrieProfilej` (Japanese). Ships as a ~17 MB base APK + ~875 MB `.obb` file in `/sdcard/Android/obb/`.
- **Crunchyroll Game Vault Release (2025):** Package ID `com.crunchyroll.gv.valkyrieprofilelenneth.game`. Ships as split APKs (~893 MB total) with no `.obb` file.
- **Engine & ABI:** Prefer `arm64-v8a` over `armeabi-v7a` when extracting `lib/`. If `libil2cpp.so` and `global-metadata.dat` are present, run **Il2CppDumper** first to recover C# class structures and method offsets.

---

## 5. Quick Start in VS Code
1. Open this folder in **Visual Studio Code**.
2. Connect your Android phone with **USB Debugging** enabled.
3. Open **Copilot Chat** (`Ctrl+Cmd+I` on macOS / `Ctrl+Alt+I` on Windows & Linux), switch the mode dropdown to **Agent**, and run:
   - `/phase1-extract` — Pulls the APK/OBB via ADB and inspects the `.so` ELF headers.
   - `/phase2-lift` — Decompiles `classes*.dex`, inspects JNI/IL2CPP symbols, and populates the 5-target CMake runtime.
   - `/phase3-match` — Sets up the Dockerized legacy Android NDK compiler and byte-matching diff scripts.

---

## 5. Embedded Reference: `.github/copilot-instructions.md`

```markdown
# Android Static Recompilation & Byte-Matching Rules (Multi-Platform)

You are assisting with a legal static recompilation and byte-matching decompilation project for an owned Android game (**Valkyrie Profile: Lenneth**), targeting cross-platform native builds across **macOS (Apple Silicon M-series / arm64)**, **Windows (x86_64 & ARM64)**, and **Linux (x86_64 & ARM64)**.

## Host Environment & Tooling Detection
Detect the user's host OS and architecture automatically before executing shell commands:
- **macOS (Apple Silicon / arm64):**
  - Use Homebrew GNU/LLVM tools: `greadelf`, `gobjdump`, `llvm-objdump`, `jadx`, `adb`, `cmake`, `ninja`, and `python3`. Never use macOS default `objdump` or `nm` on ELF `.so` files.
- **Windows 11 (x86_64 or ARM64):**
  - Use `llvm-readelf`, `llvm-objdump`, `jadx`, `adb`, `cmake`, `ninja`, and `python3` via PowerShell or WSL2.
  - Manage C++ dependencies (`SDL2`, `ANGLE`) via `vcpkg` using explicit triplets (`x64-windows`, `arm64-windows`).
- **Linux (x86_64 or ARM64):**
  - Use standard GNU/LLVM tools (`readelf`, `objdump`, `llvm-objdump`, `jadx`, `adb`, `cmake`, `ninja`, `python3`) and system/vcpkg packages for `SDL2` and `ANGLE` (`libEGL`, `libGLESv2`).
- **Context Protection:** Never dump large assembly outputs, symbol tables, or hex dumps directly to stdout. Always redirect outputs to files inside `./analysis/` and read small slices using `grep` or `Select-String` or Python scripts.

## Target Build Matrix (`./native_port/`)
All native runtime code and CMake configurations must remain strictly cross-platform (C++17) and support these 5 build targets via `CMakePresets.json`:
1. `macos-arm64` — macOS Apple Silicon (M1/M2/M3/M4), linking SDL2 + ANGLE (Metal backend).
2. `windows-x64` — Windows x86_64 (`x64-windows`), linking SDL2 + ANGLE (Direct3D 11 backend).
3. `windows-arm64` — Windows on ARM (`arm64-windows`), linking SDL2 + ANGLE (Direct3D 11 backend).
4. `linux-x64` — Linux x86_64, linking SDL2 + ANGLE / OpenGL ES 2.0 (EGL + GLESv2).
5. `linux-arm64` — Linux ARM64 (AArch64), linking SDL2 + ANGLE / OpenGL ES 2.0 (EGL + GLESv2).

Avoid platform-specific Win32, Cocoa, or X11 calls in shared game/shim code; route all windowing, input, audio, and file I/O through **SDL2** and all graphics through **OpenGL ES 2.0 (ANGLE)**.

## Game-Specific Intelligence: Valkyrie Profile: Lenneth
- **Known Package IDs:**
  - Original Square Enix release (2018): `com.square_enix.android_googleplay.ValkyrieProfilew` (Global/Western) or `com.square_enix.android_googleplay.ValkyrieProfilej` (Japanese). Uses a ~17 MB base APK + ~875 MB `.obb` file in `/sdcard/Android/obb/`.
  - Crunchyroll Game Vault release (2025): `com.crunchyroll.gv.valkyrieprofilelenneth.game`. Uses split APKs (~893 MB total) with no `.obb` file.
- **ABI Priority:** Prefer `arm64-v8a` over `armeabi-v7a` if both exist in `./extracted/lib/`, as 64-bit AArch64 maps cleanly to native 64-bit targets (`arm64` and `x86_64`).
- **Engine Check (Unity / IL2CPP vs. Native C++):**
  - Check `./extracted/lib/` for `libil2cpp.so` and `libunity.so`, and check `./extracted/assets/bin/Data/Managed/Metadata/global-metadata.dat`.
  - If present, prioritize **Il2CppDumper** to recover C# class definitions, method names, and offsets before doing raw assembly lifting.

## Workspace Directory Structure
Maintain this exact folder hierarchy:
- `./raw_apk/` — Pulled `base.apk` and any `split_config.*.apk` files.
- `./raw_obb/` — Expansion `.obb` data files from `/sdcard/Android/obb/`.
- `./extracted/` — Unzipped APK contents (`lib/`, `assets/`, `classes*.dex`).
- `./decompiled_java/` — JADX decompilation output of `classes*.dex`.
- `./analysis/` — ELF headers, symbol tables, `.comment` compiler info, `.plt` imports, IL2CPP dumps, and `jni_interface.md`.
- `./native_port/` — Cross-platform CMake project (`CMakeLists.txt` + `CMakePresets.json`) linking `SDL2` and `ANGLE` for all 5 targets.
- `./matching/` — Python function splitters, target `.s` assembly slices, Docker/NDK compiler wrappers, and byte-matching diff scripts.
```

---

## 6. Embedded Reference: `CLAUDE.md`

```markdown
# CLAUDE.md — Android Static Recompilation & Byte-Matching Rules (Multi-Platform)

You are assisting with a legal static recompilation and byte-matching decompilation project for an owned Android game (**Valkyrie Profile: Lenneth**), targeting native builds across **macOS (Apple Silicon M-series / arm64)**, **Windows (x86_64 & ARM64)**, and **Linux (x86_64 & ARM64)**.

## Host Environment & Tooling
- **Detect Host OS & Arch First:**
  - **macOS (Apple Silicon):** Use Homebrew GNU/LLVM tools (`greadelf`, `gobjdump`, `llvm-objdump`, `jadx`, `adb`, `cmake`, `ninja`, `python3`). Never use macOS BSD `objdump` or `nm` on ELF `.so` files.
  - **Windows 11 (x64 / ARM64):** Use `llvm-readelf`, `llvm-objdump`, `jadx`, `adb`, `cmake`, `ninja`, `python3`, and `vcpkg` (`x64-windows` / `arm64-windows`).
  - **Linux (x64 / ARM64):** Use `readelf`, `objdump`, `llvm-objdump`, `jadx`, `adb`, `cmake`, `ninja`, `python3`.
- **Context Safety:** Never dump massive assembly or `readelf` outputs directly to stdout. Always redirect output to files in `./analysis/` and inspect specific slices with `grep`, `Select-String`, or Python.

## Cross-Platform Build Matrix (`./native_port/`)
Maintain a portable C++17 codebase in `./native_port/` configured via `CMakeLists.txt` and `CMakePresets.json` for all 5 targets:
1. `macos-arm64` (macOS Apple Silicon M-series, ANGLE -> Metal)
2. `windows-x64` (Windows x86_64, ANGLE -> Direct3D 11)
3. `windows-arm64` (Windows ARM64, ANGLE -> Direct3D 11)
4. `linux-x64` (Linux x86_64, ANGLE / EGL + GLESv2)
5. `linux-arm64` (Linux ARM64, ANGLE / EGL + GLESv2)

## Valkyrie Profile: Lenneth Specifics
- **Package IDs:** `com.square_enix.android_googleplay.ValkyrieProfilew`, `com.square_enix.android_googleplay.ValkyrieProfilej`, or `com.crunchyroll.gv.valkyrieprofilelenneth.game`.
- **Data Layout:** Square Enix release uses a ~17 MB base APK + ~875 MB `.obb`; Crunchyroll release uses split APKs (~893 MB total).
- **ABI & Engine Check:** Prefer `arm64-v8a` over `armeabi-v7a`. Check for `libil2cpp.so` + `global-metadata.dat` first; if Unity IL2CPP is used, run **Il2CppDumper** before raw assembly lifting.

## Directory Layout
- `./raw_apk/` & `./raw_obb/`: Original files pulled via ADB.
- `./extracted/`: Unzipped APK contents.
- `./decompiled_java/`: JADX output from `classes*.dex`.
- `./analysis/`: Symbol tables, `.comment` compiler strings, IL2CPP dumps, and `jni_interface.md`.
- `./native_port/`: Cross-platform CMake + SDL2 + ANGLE runtime shim (`CMakePresets.json` for all 5 targets).
- `./matching/`: Function splitter, legacy NDK compiler scripts, and byte diffing.
```
