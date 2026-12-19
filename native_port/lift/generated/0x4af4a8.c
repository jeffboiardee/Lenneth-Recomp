#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setAlpha @ 0x4af4a8

/* WindowManager_WINDOW_DATA_setAlpha(int, bool) */

void __thiscall WindowManager_WINDOW_DATA_setAlpha(WINDOW_DATA *self,int param_1,bool param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0xf8);
  *(int *)(((unsigned char *)self) + 0xf8) = param_1;
  ((unsigned char *)self)[0x103] = (unsigned char)(((unsigned char *)self)[0x103] | iVar1 != param_1);
  if (param_2) {
    WindowManager_WINDOW_DATA_updateAlpha(self);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x103) = 0x0;
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_setAlpha(0x3af4a8UL, (void *)static_cast<void (*)(WINDOW_DATA *, int, bool)>(&WindowManager_WINDOW_DATA_setAlpha));
