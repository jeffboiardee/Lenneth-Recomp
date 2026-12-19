#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollAreaHeight @ 0x4af4ec

/* WindowManager_WINDOW_DATA_setScrollAreaHeight(int) */

void __thiscall WindowManager_WINDOW_DATA_setScrollAreaHeight(WINDOW_DATA *self,int param_1)

{
  ScrollModule_setScrollAreaHeight(*(ScrollModule **)(((unsigned char *)self) + 0xe8),param_1);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_setScrollAreaHeight(0x3af4ecUL, (void *)static_cast<void (*)(WINDOW_DATA *, int)>(&WindowManager_WINDOW_DATA_setScrollAreaHeight));
