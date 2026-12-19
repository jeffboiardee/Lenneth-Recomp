#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// open @ 0x4bbde4

/* CommonDialogButtons_open(int) */

void CommonDialogButtons_open(int param_1)

{
  *(undefined1 *)((ulong)(uint)param_1 + 0xb2) = 1;
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_open(0x3bbde4UL, (void *)static_cast<void (*)(int)>(&CommonDialogButtons_open));
