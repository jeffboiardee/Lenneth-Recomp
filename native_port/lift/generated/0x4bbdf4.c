#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// close @ 0x4bbdf4

/* CommonDialogButtons_close(int) */

void CommonDialogButtons_close(int param_1)

{
  *(undefined1 *)((ulong)(uint)param_1 + 0xb0) = 0;
  *(undefined1 *)((ulong)(uint)param_1 + 0xb2) = 0;
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_close(0x3bbdf4UL, (void *)static_cast<void (*)(int)>(&CommonDialogButtons_close));
