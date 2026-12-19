#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009867a0 @ 0x9867a0

void FUN_009867a0(long *param_1,char *param_2,uint param_3,long param_4) LIFT_C_LABEL("FUN_009867a0");
void FUN_009867a0(long *param_1,char *param_2,uint param_3,long param_4)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  long lVar5;
  ulong uVar6;
  undefined4 uVar7;
  long lVar8;
  
  uVar7 = (undefined4)(param_4 + (ulong)param_3);
  if (param_3 < 0xe) {
    if (((param_3 < 6) || (*param_2 != 'J')) || (param_2[1] != 'F')) goto LAB_009867cc;
    cVar1 = param_2[2];
  }
  else {
    if ((*param_2 != 'J') || (param_2[1] != 'F')) goto LAB_009867cc;
    cVar1 = param_2[2];
    if (cVar1 == 'I') {
      if ((param_2[3] == 'F') && (param_2[4] == '\0')) {
        *(undefined4 *)(param_1 + 0x2f) = 1;
        cVar1 = param_2[5];
        *(char *)((long)param_1 + 0x17c) = cVar1;
        *(char *)((long)param_1 + 0x17d) = param_2[6];
        *(char *)((long)param_1 + 0x17e) = param_2[7];
        *(ushort *)(param_1 + 0x30) = CONCAT11(param_2[8],param_2[9]);
        *(ushort *)((long)param_1 + 0x182) = CONCAT11(param_2[10],param_2[0xb]);
        if (1 < (byte)(cVar1 - 1U)) {
          lVar5 = *param_1;
          *(undefined4 *)(lVar5 + 0x28) = 0x7a;
          *(uint *)(lVar5 + 0x2c) = (uint)*(byte *)((long)param_1 + 0x17c);
          *(uint *)(*param_1 + 0x30) = (uint)*(byte *)((long)param_1 + 0x17d);
          lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
        }
        lVar5 = *param_1;
        uVar3 = *(ushort *)(param_1 + 0x30);
        *(uint *)(lVar5 + 0x2c) = (uint)*(byte *)((long)param_1 + 0x17c);
        uVar4 = *(ushort *)((long)param_1 + 0x182);
        *(uint *)(lVar5 + 0x30) = (uint)*(byte *)((long)param_1 + 0x17d);
        *(uint *)(lVar5 + 0x38) = (uint)uVar4;
        *(uint *)(lVar5 + 0x34) = (uint)uVar3;
        *(uint *)(lVar5 + 0x3c) = (uint)*(byte *)((long)param_1 + 0x17e);
        *(undefined4 *)(lVar5 + 0x28) = 0x59;
        lift_icall((void *)(lVar5 + 8), param_1,1);
        uVar6 = 0;
        bVar2 = 0;
        if (param_2[0xd] != '\0' || param_2[0xc] != '\0') {
          lVar5 = *param_1;
          *(undefined4 *)(lVar5 + 0x28) = 0x5c;
          *(uint *)(lVar5 + 0x2c) = (uint)(byte)param_2[0xc];
          *(uint *)(*param_1 + 0x30) = (uint)(byte)param_2[0xd];
          lift_icall((void *)(*param_1 + 8), param_1,1);
          bVar2 = param_2[0xc];
          uVar6 = (ulong)(byte)param_2[0xd];
        }
        lVar5 = param_4 + (ulong)param_3 + -0xe;
        if (bVar2 * uVar6 * 3 == lVar5) {
          return;
        }
        lVar8 = *param_1;
        *(int *)(lVar8 + 0x2c) = (int)lVar5;
        *(undefined4 *)(lVar8 + 0x28) = 0x5a;
        lift_icall((void *)(*param_1 + 8), param_1,1);
        return;
      }
      goto LAB_009867cc;
    }
  }
  if (((cVar1 == 'X') && (param_2[3] == 'X')) && (param_2[4] == '\0')) {
    cVar1 = param_2[5];
    lVar5 = *param_1;
    if (cVar1 == '\x11') {
      *(undefined4 *)(lVar5 + 0x2c) = uVar7;
      *(undefined4 *)(lVar5 + 0x28) = 0x6f;
      lift_icall((void *)(*param_1 + 8), param_1,1);
      return;
    }
    if (cVar1 == '\x13') {
      *(undefined4 *)(lVar5 + 0x2c) = uVar7;
      *(undefined4 *)(lVar5 + 0x28) = 0x70;
      lift_icall((void *)(*param_1 + 8), param_1,1);
      return;
    }
    if (cVar1 == '\x10') {
      *(undefined4 *)(lVar5 + 0x2c) = uVar7;
      *(undefined4 *)(lVar5 + 0x28) = 0x6e;
      lift_icall((void *)(*param_1 + 8), param_1,1);
      return;
    }
    *(undefined4 *)(lVar5 + 0x28) = 0x5b;
    *(uint *)(lVar5 + 0x2c) = (uint)(byte)param_2[5];
    *(undefined4 *)(*param_1 + 0x30) = uVar7;
    lift_icall((void *)(*param_1 + 8), (void *)param_1);
    return;
  }
LAB_009867cc:
  lVar5 = *param_1;
  *(undefined4 *)(lVar5 + 0x2c) = uVar7;
  *(undefined4 *)(lVar5 + 0x28) = 0x4f;
  lift_icall((void *)(*param_1 + 8), param_1,1);
  return;
}


static lift_fn_register lift_reg_FUN_009867a0(0x8867a0UL, (void *)static_cast<void (*)(long *, char *, uint, long)>(&FUN_009867a0));
