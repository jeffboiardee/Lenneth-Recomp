---
mode: agent
description: Extract Valkyrie Profile Lenneth APK/OBB via ADB and analyze native .so ELF headers (macOS / Windows / Linux)
---

Execute Phase 1 of the Android recompilation setup:

1. Detect the current host OS and CPU architecture (macOS arm64, Windows x64/arm64, or Linux x64/arm64) and verify that `adb`, `jadx`, and ELF inspection tools (`greadelf`/`llvm-objdump` on macOS, `llvm-readelf`/`llvm-objdump` on Windows, or `readelf`/`objdump` on Linux) are available.
2. Create the workspace folders: `raw_apk`, `raw_obb`, `extracted`, `decompiled_java`, `analysis`, `native_port`, and `matching`.
3. Run `adb shell pm list packages` and filter for `ValkyrieProfile` or `valkyrie` (checking for `com.square_enix.android_googleplay.ValkyrieProfilew`, `ValkyrieProfilej`, or `com.crunchyroll.gv.valkyrieprofilelenneth.game`). Confirm the detected package name with me before pulling.
4. Once confirmed, run `adb shell pm path <package_name>` and pull all returned `.apk` files (including `split_config.*.apk`) into `./raw_apk/`. Also check `/sdcard/Android/obb/<package_name>/` and pull any `.obb` files into `./raw_obb/`.
5. Unzip all APKs into `./extracted/`.
6. Inspect `./extracted/lib/` (prioritizing `arm64-v8a` if present, alongside `armeabi-v7a`) and check for Unity (`libil2cpp.so`, `libunity.so`, `global-metadata.dat`). Save the outputs of ELF header inspection (`-h`), symbol table (`-s`), and compiler string (`-p .comment`) for the primary game `.so` file into `./analysis/`. Summarize the ABIs, `.so` files, engine type, symbol status, and compiler version.
