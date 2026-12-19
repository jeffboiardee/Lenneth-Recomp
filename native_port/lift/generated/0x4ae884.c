#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButton @ 0x4ae884

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WindowManager_WINDOW_DATA_addButton(int, char const*, int, int, int, int,
   WindowManager::SCROLL_BUTTON_TYPE, unsigned int) */

void WindowManager_WINDOW_DATA_addButton(long param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009e52d8, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009e52d0, 0, 8);
  *(undefined8 *)(param_1 + 0x108) = *(undefined8 *)(param_1 + 0xe8);
  *(undefined1 *)(param_1 + 0x138) = 0;
  *(undefined8 *)(param_1 + 0x130) = uVar2;
  *(undefined8 *)(param_1 + 0x128) = uVar1;
  WindowManager_ButtonDataMgr_addButton((ButtonDataMgr *)(param_1 + 0x108));
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_addButton(0x3ae884UL, (void *)static_cast<void (*)(long)>(&WindowManager_WINDOW_DATA_addButton));
