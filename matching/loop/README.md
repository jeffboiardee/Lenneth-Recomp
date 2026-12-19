Lift-loop helpers (written 2026-12-18). Run from anywhere; outputs go to matching/loop/work/.
- cycle.sh [decomp_dir]  lift (optional), rebuild valkyrie_game, run from work/run, print the failure head.
  work/run needs symlinks to ANGLE libEGL.dylib/libGLESv2.dylib (their install names are ./libEGL.dylib).
- next.sh <tag> <ghidra_addr>  decompile one function, walk its unlifted callees (closure.py/walk.sh), lift all, cycle.
- closure.py  lists callees of a decomp dir that are neither lifted nor hand-registered; skips cri* (CRI middleware is
  replaced by lift/cpk_archive).  Needs /opt/homebrew/opt/llvm/bin/llvm-cxxfilt (macOS c++filt does not demangle).
Ghidra address = vaddr + 0x100000.

## Fix-up scripts added 2026-12-18
- `syncprotos.py <addr-list>`: after re-lifting bodies whose prototype changed (e.g. `this` added), rewrite their typed
  prototypes in engine_stubs.h (the incremental lifter only replaces variadic ones).
- `addregs.py`: add the missing `lift_fn_register` to bodies renamed `NAME__0x<addr>` (run by go.sh/goclass.sh).
- `addoverloads.py`: declare renamed overloads (`NAME__0x...` + inline forwarding `NAME`) and same-name overloads
  missing from engine_stubs.h. Appends at the end of the header.
- `unsplit.py <addr>...`: regroup Ghidra-split stack locals (local_X/uStack_Y runs, address-taken) into one byte
  buffer with typed references, so callee writes stay inside the original object (fixes __stack_chk_fail).
- `fixicall.py [--apply]`: add the vtable owner as receiver to zero-argument `lift_icall` calls.
- `fixcodecall.py [--apply]`: rewrite `((code)lift_resolve(x))(args)` (variadic: args on the stack on Apple arm64) to
  `lift_fcall(x, args)`.
- `fixfloatbits.py [--dry] [files]`: rewrite Ghidra float *bit views* of register pairs (`(float)uVar` with uVar
  undefined8/ulong/undefined4, `(float)((ulong)x >> 0x20)`, `(float)*(undefined8 *)p`) to `lift_f32lo/hi` (ghidra_shim.h).
  As C++ casts they convert by value. Idempotent; run by go.sh/goclass.sh. (CONCAT44 itself keeps float bits since
  2026-12-18.)
- `unsplit.py` also bridges alignment padding (< 8 bytes) between locals, so a struct with a trailing bool field
  (ss::State) stays in one buffer.
- `vtslot.py <Class|vtable-vaddr> [offsets...]`: name the virtual function at each vtable offset (from relocs_all.txt),
  e.g. `vtslot.py ss::CustomSprite 0x90 0xb8`. Use it to check every `lift_icall(*obj + off, ...)` call site.
- `gltrace.c`: GL call tracer for DYLD_INSERT_LIBRARIES (draw calls with vertex data, texture uploads dumped as PPM,
  FBO readback). Build and env vars are in its header. Typical: `GLT=1 GLT_DIR=/tmp/tex DYLD_INSERT_LIBRARIES=...
  VALKYRIE_FRAMES=600 valkyrie_game`.
- GhidraThiscallFix.java (matching/): sets __thiscall on class members whose prototype lacks `this`; GhidraCallersOf.java
  lists the bodies whose decompile changes.
