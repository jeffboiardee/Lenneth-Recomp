#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00968ab8 @ 0x968ab8

int FUN_00968ab8(long param_1,undefined8 param_2,uint *param_3,ulong *param_4,int param_5) LIFT_C_LABEL("FUN_00968ab8");
int FUN_00968ab8(long param_1,undefined8 param_2,uint *param_3,ulong *param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  ulong uVar4;
  ulong uVar5;
  uint uVar6;
  
  uVar6 = 0x400;
  if (param_5 == 0) {
    do {
      if (*(int *)(param_1 + 0x180) == 0) {
        uVar1 = *param_3;
        if (uVar1 < uVar6) {
          uVar6 = uVar1;
        }
        *param_3 = uVar1 - uVar6;
        if (uVar6 != 0) {
          png_crc_read(param_1,param_2,uVar6);
        }
        *(undefined8 *)(param_1 + 0x178) = param_2;
        *(uint *)(param_1 + 0x180) = uVar6;
      }
      if (*(int *)(param_1 + 0x198) == 0) {
        uVar4 = *param_4;
        uVar5 = uVar4;
        if (0xfffffffe < uVar4) {
          uVar5 = 0xffffffff;
        }
        *param_4 = uVar4 - uVar5;
        uVar3 = (undefined4)uVar4;
        if (0xfffffffe < uVar4) {
          uVar3 = 0xffffffff;
        }
        *(undefined4 *)(param_1 + 0x198) = uVar3;
      }
      uVar3 = 2;
      if (*param_3 != 0) {
        uVar3 = 0;
      }
      iVar2 = inflate(param_1 + 0x178,uVar3);
      if (iVar2 != 0) goto LAB_00968b9c;
    } while ((*param_4 != 0) || (*(int *)(param_1 + 0x198) != 0));
    uVar6 = 0;
    uVar5 = 0;
    iVar2 = 0;
  }
  else {
    do {
      if (*(int *)(param_1 + 0x180) == 0) {
        uVar1 = *param_3;
        if (uVar1 < uVar6) {
          uVar6 = uVar1;
        }
        *param_3 = uVar1 - uVar6;
        if (uVar6 != 0) {
          png_crc_read(param_1,param_2,uVar6);
        }
        *(uint *)(param_1 + 0x180) = uVar6;
        *(undefined8 *)(param_1 + 0x178) = param_2;
      }
      if (*(int *)(param_1 + 0x198) == 0) {
        uVar4 = *param_4;
        uVar3 = (undefined4)uVar4;
        uVar5 = uVar4;
        if (0xfffffffe < uVar4) {
          uVar3 = 0xffffffff;
          uVar5 = 0xffffffff;
        }
        *param_4 = uVar4 - uVar5;
        *(undefined4 *)(param_1 + 0x198) = uVar3;
      }
      uVar3 = 4;
      if (*param_3 != 0) {
        uVar3 = 0;
      }
      iVar2 = inflate(param_1 + 0x178,uVar3);
      if (iVar2 != 0) goto LAB_00968b9c;
    } while ((*param_4 != 0) || (*(int *)(param_1 + 0x198) != 0));
    uVar6 = 0;
    uVar5 = 0;
    iVar2 = 0;
  }
LAB_00968ba4:
  *param_4 = uVar5 + uVar6;
  *(undefined4 *)(param_1 + 0x198) = 0;
  png_zstream_error(param_1,iVar2);
  return iVar2;
LAB_00968b9c:
  uVar5 = *param_4;
  uVar6 = *(uint *)(param_1 + 0x198);
  goto LAB_00968ba4;
}


static lift_fn_register lift_reg_FUN_00968ab8(0x868ab8UL, (void *)static_cast<int (*)(long, undefined8, uint *, ulong *, int)>(&FUN_00968ab8));
