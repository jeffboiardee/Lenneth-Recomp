#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004e62f0 @ 0x4e62f0

void FUN_004e62f0(undefined2 param_1,byte param_2) LIFT_C_LABEL("FUN_004e62f0");
void FUN_004e62f0(undefined2 param_1,byte param_2)

{
  glEnable(0xbe2);
  glGetError();
  switch(param_1) {
  case 0:
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(0x302,0x303);
    glGetError();
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(param_2 + 1 >> 1),(undefined3)(*(int32_t *)&DAT_00bf600c)));
    goto LAB_004e63c4;
  case 1:
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(1,1);
    glGetError();
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13(param_2,(undefined3)(*(int32_t *)&DAT_00bf600c)));
    break;
  case 2:
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(0,0x301);
    glGetError();
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) & 0xffffff);
LAB_004e63c4:
    glColorMask(1,1,1,0);
    glGetError();
    return;
  case 3:
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(1,1);
    glGetError();
    *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(param_2 + 1 >> 2),(undefined3)(*(int32_t *)&DAT_00bf600c)));
  }
  return;
}


static lift_fn_register lift_reg_FUN_004e62f0(0x3e62f0UL, (void *)static_cast<void (*)(undefined2, byte)>(&FUN_004e62f0));
