#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FSetDefDrawEnv @ 0x4f95ac

/* FSetDefDrawEnv(DRAWENV*, int, int, int, int) */

void FSetDefDrawEnv(DRAWENV *param_1,int param_2,int param_3,int param_4,int param_5)

{
  *(undefined2 *)(((unsigned char *)param_1) + 0x14) = 10;
  *(short *)param_1 = (short)param_2;
  *(short *)(((unsigned char *)param_1) + 2) = (short)param_3;
  *(short *)(((unsigned char *)param_1) + 4) = (short)param_4;
  *(short *)(((unsigned char *)param_1) + 6) = (short)param_5;
  *(short *)(((unsigned char *)param_1) + 8) = (short)param_2;
  *(short *)(((unsigned char *)param_1) + 10) = (short)param_3;
  *(undefined8 *)(((unsigned char *)param_1) + 0xc) = 0;
  ((unsigned char *)param_1)[0x16] = (unsigned char)0x1;
  ((unsigned char *)param_1)[0x17] = (unsigned char)(param_5 != 0x1e0);
  *(undefined4 *)(((unsigned char *)param_1) + 0x18) = 0;
  return;
}


static lift_fn_register lift_reg_FSetDefDrawEnv(0x3f95acUL, (void *)static_cast<void (*)(DRAWENV *, int, int, int, int)>(&FSetDefDrawEnv));
