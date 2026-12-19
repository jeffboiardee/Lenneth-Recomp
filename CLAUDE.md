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
