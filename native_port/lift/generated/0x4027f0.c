#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// onKeyReleased @ 0x4027f0

/* fine_lib_Lib_MultiInput_onKeyReleased(cocos2d::EventKeyboard::KeyCode, cocos2d::Event*) */

void fine_lib_Lib_MultiInput_onKeyReleased(long param_1,int param_2)

{
  if (param_2 == 6) {
    *(undefined1 *)(param_1 + 0x104) = 1;
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_onKeyReleased(0x3027f0UL, (void *)static_cast<void (*)(long, int)>(&fine_lib_Lib_MultiInput_onKeyReleased));
