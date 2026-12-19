#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollBar @ 0x4af530

/* WindowManager_WINDOW_DATA_setScrollBar(bool) */

void __thiscall WindowManager_WINDOW_DATA_setScrollBar(WINDOW_DATA *self,bool param_1)

{
  float fVar1;
  
  if (*(ScrollModule **)(((unsigned char *)self) + 0x108) == (ScrollModule *)0x0) {
    return;
  }
  fVar1 = 1.0;
  if (!param_1) {
    fVar1 = 0.0;
  }
  ScrollModule_setScrollBarAlpha(*(ScrollModule **)(((unsigned char *)self) + 0x108),fVar1);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_setScrollBar(0x3af530UL, (void *)static_cast<void (*)(WINDOW_DATA *, bool)>(&WindowManager_WINDOW_DATA_setScrollBar));
