#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e62f0(undefined2 param_1,byte param_2);
// FUN_004e6258 @ 0x4e6258

void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
void FUN_004e6258(undefined8 param_1,uint param_2)

{
  if ((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8)[0x20] != '\0') {
    FUN_004e62f0((undefined2)(param_1), (byte)(param_2));
    return;
  }
  glEnable(0xbe2);
  glGetError();
  glBlendEquation(0x8006);
  glGetError();
  glBlendFunc(0x302,0x303);
  glGetError();
  lift_load(&DAT_00bf600c, 3, 1) = (undefined1)param_2;
  if ((~param_2 & 0xff) == 0) {
    return;
  }
  glColorMask(1,1,1,0);
  glGetError();
  return;
}


static lift_fn_register lift_reg_FUN_004e6258(0x3e6258UL, (void *)static_cast<void (*)(undefined8, uint)>(&FUN_004e6258));
