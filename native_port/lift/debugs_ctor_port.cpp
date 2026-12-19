#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Debugs::Debugs() (vaddr 0x3a5ae8). The original builds a 100-entry debug-rectangle vector
// and creates a Lib_TouchButton virtual-pad overlay for the on-screen debug HUD. Debugs::saveBinary (the
// only member this bring-up exercises, via CVPSystemData_Save -> _saveBinary) ignores `self` entirely --
// it operates purely on its own parameters -- so the debug-HUD setup is dead weight here and pulls in
// more virtual-call/asset-loading surface (Rect/Color3B ctors, touch-button texture loads) than this
// bring-up needs. This port zero-initializes the same field range the original ctor does, leaving every
// container in its well-formed empty state (libc++ vector's begin/end/cap all null), and skips the debug
// rectangle pool and virtual-pad button entirely.
namespace {

void debugs_ctor(void *self) {
  // Matches the field range the original touches: offsets 0x08..0xd0 (through the trailing
  // this[200]/+0xcc fields), all left zeroed/empty rather than populated.
  std::memset(static_cast<unsigned char *>(self) + 0x08, 0, 0xd0 - 0x08);
}

}  // namespace

static lift_fn_register lift_reg_debugs_ctor(0x3a5ae8UL, reinterpret_cast<void *>(&debugs_ctor));
