#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawRect @ 0x4aeaf8

/* WindowManager_WINDOW_DATA_drawRect(int, int, int, int, int, bool) */

void __thiscall
WindowManager_WINDOW_DATA_drawRect(WINDOW_DATA *self,int param_1,int param_2,int param_3,int param_4,int param_5,
          bool param_6)

{
  int iVar1;
  bool bVar2;
  
  if (((*(float *)self == (float)param_1) && (*(float *)(((unsigned char *)self) + 4) == (float)param_2)) &&
     (*(float *)(((unsigned char *)self) + 8) == (float)param_3)) {
    bVar2 = *(float *)(((unsigned char *)self) + 0xc) != (float)param_4;
  }
  else {
    bVar2 = true;
  }
  *(float *)self = (float)param_1;
  *(float *)(((unsigned char *)self) + 4) = (float)param_2;
  *(float *)(((unsigned char *)self) + 8) = (float)param_3;
  *(float *)(((unsigned char *)self) + 0xc) = (float)param_4;
  iVar1 = *(int *)(((unsigned char *)self) + 0xf8);
  ((unsigned char *)self)[0x102] = (unsigned char)(((unsigned char *)self)[0x102] | bVar2);
  *(int *)(((unsigned char *)self) + 0xf8) = param_5;
  ((unsigned char *)self)[0x103] = (unsigned char)(((unsigned char *)self)[0x103] | iVar1 != param_5);
  WindowManager_WINDOW_DATA_update(self,param_6);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_drawRect(0x3aeaf8UL, (void *)static_cast<void (*)(WINDOW_DATA *, int, int, int, int, int, bool)>(&WindowManager_WINDOW_DATA_drawRect));
