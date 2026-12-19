#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// rcos @ 0x4f575c

/* xpLibgte_rcos(int) */

undefined4 xpLibgte_rcos(int param_1)

{
  return *(undefined4 *)(&DAT_009edd60 + (ulong)(param_1 & 0xfff) * 4);
}


static lift_fn_register lift_reg_xpLibgte_rcos(0x3f575cUL, (void *)static_cast<undefined4 (*)(int)>(&xpLibgte_rcos));
