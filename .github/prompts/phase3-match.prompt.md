---
mode: agent
description: Set up the legacy Android NDK byte-matching pipeline and diff verifier
---

Execute Phase 3 to set up byte-matching verification in `./matching/`:

1. Read the original compiler string from `./analysis/` and identify the exact historical Android NDK version and target compiler flags (for `arm64-v8a` AArch64 or `armeabi-v7a` ARMv7).
2. Create `./matching/Dockerfile` using a lightweight Linux container image configured to download and run that legacy Android NDK toolchain seamlessly on macOS (Apple Silicon via Rosetta/Docker), Windows 11 (Docker Desktop / WSL2), or Linux.
3. Write `./matching/split_functions.py` to parse the main `.so` symbol table (or `script.json` from Il2CppDumper) and dump individual function assembly and raw bytes into `./matching/target_asm/`.
4. Write `./matching/verify_match.py` to compile a target C/C++ file inside the legacy NDK container, extract the compiled `.text` bytes, and output a line-by-line assembly/hex diff against `./matching/target_asm/`.
5. Select the smallest non-trivial leaf function from `./matching/target_asm/`, write an initial C/C++ implementation in `./matching/src/`, and run `verify_match.py` to test the pipeline.
