#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098e070(long param_1) LIFT_C_LABEL("FUN_0098e070");
// jinit_2pass_quantizer @ 0x98fb10

void lift_c_jinit_2pass_quantizer(long *param_1) LIFT_C_LABEL("jinit_2pass_quantizer");
void lift_c_jinit_2pass_quantizer(long *param_1)

{
  int iVar1;
  int iVar2;
  undefined8 *puVar3;
  long lVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  long lVar7;
  
  puVar3 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x58);
  param_1[0x52] = (long)puVar3;
  lVar7 = param_1[0x12];
  *puVar3 = (undefined8)(lift_code_addr(LAB_0098e3f4));
  puVar3[3] = (undefined8)(lift_code_addr(LAB_0098e3e4));
  puVar3[8] = (undefined8)(0);
  puVar3[10] = (undefined8)(0);
  if ((int)lVar7 != 3) {
    puVar6 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar6 + 5) = 0x30;
    lift_fcall((unsigned long)(*puVar6), param_1);
  }
  lVar7 = 0;
  lVar4 = lift_icall((void *)(param_1[1]), param_1,1,0x100);
  puVar3[6] = (undefined8)(lVar4);
  while( true ) {
    uVar5 = lift_icall((void *)(param_1[1] + 8), param_1,1,0x1000);
    *(undefined8 *)(lVar4 + lVar7) = uVar5;
    lVar7 = lVar7 + 8;
    if (lVar7 == 0x100) break;
    lVar4 = puVar3[6];
  }
  iVar1 = *(int *)((long)param_1 + 0x84);
  *(undefined4 *)(puVar3 + 7) = 1;
  if (iVar1 == 0) {
    iVar1 = (int)param_1[0xe];
    puVar3[4] = (undefined8)(0);
  }
  else {
    iVar2 = (int)param_1[0xf];
    if (iVar2 < 8) {
      lVar7 = *param_1;
      *(undefined4 *)(lVar7 + 0x2c) = 8;
      *(undefined4 *)(lVar7 + 0x28) = 0x3a;
      lift_icall((void *)(*param_1), param_1);
    }
    else if (0x100 < iVar2) {
      lVar7 = *param_1;
      *(undefined4 *)(lVar7 + 0x2c) = 0x100;
      *(undefined4 *)(lVar7 + 0x28) = 0x3b;
      lift_icall((void *)(*param_1), param_1);
    }
    uVar5 = lift_icall((void *)(param_1[1] + 0x10), param_1,1,iVar2,3);
    puVar3[4] = (undefined8)(uVar5);
    iVar1 = (int)param_1[0xe];
    *(int *)(puVar3 + 5) = iVar2;
  }
  if (iVar1 == 0) {
    return;
  }
  *(undefined4 *)(param_1 + 0xe) = 2;
  uVar5 = lift_icall((void *)(param_1[1] + 8), param_1,1,(ulong)((long)param_1[0x11] + 2) * 6);
  puVar3[8] = (undefined8)(uVar5);
  FUN_0098e070((long)(param_1));
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_2pass_quantizer_88fb10(0x88fb10UL, (void *)static_cast<void (*)(long *)>(&lift_c_jinit_2pass_quantizer));
