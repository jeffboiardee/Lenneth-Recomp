#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x4ea3f8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* xpLibpad_Init() */

extern "C" void xpLibpad_Init(void)

{
  // NOTE: hand-fixed, same as CSoundDriver::CSoundDriver (0x5c6ac4): Ghidra's "uRamXXXXXXXX"/"ram0xXXXXXXXX"
  // names for wide accesses 8 bytes past an already-declared _DAT_ macro aren't auto-declared by the lift
  // pipeline. Rewritten as explicit wide pointer writes through the existing _DAT_ macros.
  *(unsigned long long *)((unsigned char *)&_DAT_00c25f30 + 8) = 0;
  _DAT_00c25f30 = 0;
  *(unsigned long long *)((unsigned char *)&_DAT_00c25f40 + 8) = 0;
  _DAT_00c25f40 = 0;
  _DAT_00c25f18 = 0;
  _DAT_00c25f10 = 0;
  _DAT_00c25f28 = 0;
  _DAT_00c25f20 = 0;
  return;
}


static lift_fn_register lift_reg_xpLibpad_Init(0x3ea3f8UL, (void *)static_cast<void (*)()>(&xpLibpad_Init));
