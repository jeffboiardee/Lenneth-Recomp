#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLinesForPad @ 0x4ad67c

/* WindowManager_ButtonDataMgr_setLinesForPad(int, int) */

void __thiscall
WindowManager_ButtonDataMgr_setLinesForPad(ButtonDataMgr *self,int param_1,int param_2)

{
  *(int *)(((unsigned char *)self) + 0x20) = param_1;
  *(int *)(((unsigned char *)self) + 0x24) = param_2;
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_setLinesForPad(0x3ad67cUL, (void *)static_cast<void (*)(ButtonDataMgr *, int, int)>(&WindowManager_ButtonDataMgr_setLinesForPad));
