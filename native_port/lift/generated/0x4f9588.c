#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FSetDefDispEnv @ 0x4f9588

/* FSetDefDispEnv(DISPENV*, int, int, int, int) */

void FSetDefDispEnv(DISPENV *param_1,int param_2,int param_3,int param_4,int param_5)

{
  undefined8 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&DAT_009f1db8, 0, 8);
  *(short *)param_1 = (short)param_2;
  *(short *)(((unsigned char *)param_1) + 2) = (short)param_3;
  *(short *)(((unsigned char *)param_1) + 4) = (short)param_4;
  *(short *)(((unsigned char *)param_1) + 6) = (short)param_5;
  *(undefined8 *)(((unsigned char *)param_1) + 8) = uVar1;
  *(undefined4 *)(((unsigned char *)param_1) + 0x10) = 0;
  return;
}


static lift_fn_register lift_reg_FSetDefDispEnv(0x3f9588UL, (void *)static_cast<void (*)(DISPENV *, int, int, int, int)>(&FSetDefDispEnv));
