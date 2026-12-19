---
mode: agent
description: Decompile Java JNI bridges, inspect IL2CPP/native symbols, and scaffold the 5-target CMake runtime
---

Execute Phase 2 using the extracted files in `./extracted/`:

1. Run `jadx -d ./decompiled_java` across all `classes*.dex` files in `./extracted/` to decompile the Java wrapper layer.
2. Search `./decompiled_java/` for `System.loadLibrary` and all `native` method declarations. Document every JNI signature and its expected C/C++ function name in `./analysis/jni_interface.md`.
3. If `libil2cpp.so` and `global-metadata.dat` are present, check for `Il2CppDumper` and dump C# class definitions, method addresses, and `script.json` into `./analysis/il2cpp_dump/`.
4. Extract the `.plt` / dynamic external imports from the target `.so` file into `./analysis/plt_imports.txt`.
5. Scaffold a cross-platform C++17 CMake project inside `./native_port/` with `CMakeLists.txt` and `CMakePresets.json` configured for all 5 targets (`macos-arm64`, `windows-x64`, `windows-arm64`, `linux-x64`, `linux-arm64`), linking `SDL2` and `ANGLE` (`EGL` + `GLESv2`) with a `main.cpp` entry point that initializes an OpenGL ES 2.0 window.
6. Create initial cross-platform C++ stub implementations for the JNI entry points listed in `./analysis/jni_interface.md`.
