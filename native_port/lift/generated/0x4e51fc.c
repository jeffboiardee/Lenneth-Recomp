#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004e51fc @ 0x4e51fc

void FUN_004e51fc(long param_1) LIFT_C_LABEL("FUN_004e51fc");
void FUN_004e51fc(long param_1)

{
  uint uVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  short sVar5;
  
  uVar1 = *(uint *)(param_1 + 8);
  uVar2 = *(uint *)(param_1 + 0xc);
  fVar4 = (float)(uVar1 >> 10 & 0x1ff);
  if (*(int *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 8) == 3) {
    sVar5 = *(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 6);
  }
  else {
    sVar5 = *(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x1a);
  }
  if ((float)(int)sVar5 <= fVar4) {
    fVar4 = fVar4 - (float)(int)sVar5;
  }
  fVar3 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
  glEnable(0xc11);
  glGetError();
  glScissor((int)(((float)(uVar1 & 0x3ff) * fVar3) / 480.0),(int)((fVar4 * fVar3) / 480.0),
            (int)(((float)(uVar2 & 0xffff) * fVar3) / 480.0),
            (int)(((float)(uVar2 >> 0x10) * fVar3) / 480.0));
  glGetError();
  return;
}


static lift_fn_register lift_reg_FUN_004e51fc(0x3e51fcUL, (void *)static_cast<void (*)(long)>(&FUN_004e51fc));
