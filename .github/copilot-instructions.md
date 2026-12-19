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
