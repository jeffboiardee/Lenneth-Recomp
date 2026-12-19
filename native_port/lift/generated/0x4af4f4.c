#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetButtonList @ 0x4af4f4

/* WindowManager_WINDOW_DATA_resetButtonList() */

void __thiscall WindowManager_WINDOW_DATA_resetButtonList(WINDOW_DATA *self)

{
  ScrollModule_resetButtonList(*(ScrollModule **)(((unsigned char *)self) + 0xe8));
  if (*(ScrollModule **)(((unsigned char *)self) + 0x108) == (ScrollModule *)0x0) {
    return;
  }
  ScrollModule_setScrollBarAlpha(*(ScrollModule **)(((unsigned char *)self) + 0x108),0.0);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_resetButtonList(0x3af4f4UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_resetButtonList));
