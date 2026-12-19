#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setWindowGroup @ 0x4afe98

/* WindowManager_setWindowGroup(int) */

void __thiscall WindowManager_setWindowGroup(WindowManager *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x20) = param_1;
  return;
}


static lift_fn_register lift_reg_WindowManager_setWindowGroup(0x3afe98UL, (void *)static_cast<void (*)(WindowManager *, int)>(&WindowManager_setWindowGroup));
