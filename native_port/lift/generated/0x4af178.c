#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setWindowType @ 0x4af178

/* WindowManager_WINDOW_DATA_setWindowType(int) */

bool __thiscall WindowManager_WINDOW_DATA_setWindowType(WINDOW_DATA *self,int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0xf4);
  if (iVar1 != param_1) {
    cocos2d_Value_clear(self);
    *(int *)(((unsigned char *)self) + 0xf4) = param_1;
  }
  return iVar1 != param_1;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_setWindowType(0x3af178UL, (void *)static_cast<bool (*)(WINDOW_DATA *, int)>(&WindowManager_WINDOW_DATA_setWindowType));
