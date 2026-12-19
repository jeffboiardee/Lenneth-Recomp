#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// rsin @ 0x4f5748

/* xpLibgte_rsin(int) */

undefined4 xpLibgte_rsin(int param_1)

{
  return *(undefined4 *)(&DAT_009e9d5c + (ulong)(param_1 & 0xfff) * 4);
}


static lift_fn_register lift_reg_xpLibgte_rsin(0x3f5748UL, (void *)static_cast<undefined4 (*)(int)>(&xpLibgte_rsin));
