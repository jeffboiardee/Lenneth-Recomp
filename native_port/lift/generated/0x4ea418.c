#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitPad @ 0x4ea418

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* xpLibpad_InitPad() */

extern "C" void xpLibpad_InitPad(void)

{
  // NOTE: hand-fixed like xpLibpad_Init (0x4ea3f8): wide accesses 8 bytes past a declared _DAT_ macro.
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


static lift_fn_register lift_reg_xpLibpad_InitPad(0x3ea418UL, (void *)static_cast<void (*)()>(&xpLibpad_InitPad));
