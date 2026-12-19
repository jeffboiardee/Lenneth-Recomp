#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateButton @ 0x4ae8b4

/* WindowManager_WINDOW_DATA_updateButton() */

void __thiscall WindowManager_WINDOW_DATA_updateButton(WINDOW_DATA *self)

{
  WindowManager_ButtonDataMgr_updateButton((ButtonDataMgr *)(((unsigned char *)self) + 0x108));
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_updateButton(0x3ae8b4UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_updateButton));
