#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
// FUN_0099f594 @ 0x99f594

ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5) LIFT_C_LABEL("FUN_0099f594");
ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5)

{
  int iVar1;
  ulong uVar2;
  long lVar3;
  uint uVar4;
  ulong uVar5;
  long *plVar6;
  
  if (param_3 < param_5) {
    iVar1 = FUN_0099f3fc();
    if (iVar1 == 0) {
      return 0xffffffff;
    }
    param_2 = *(long *)(param_1 + 0x10);
    param_3 = *(int *)(param_1 + 0x18);
  }
  uVar4 = param_3 - param_5;
  uVar5 = (ulong)uVar4;
  uVar2 = (ulong)(int)(*(uint *)(&DAT_00a6af50 + (long)param_5 * 4) &
                      (uint)(param_2 >> (uVar5 & 0x3f)));
  if (*(long *)(param_4 + (long)param_5 * 8) < (long)uVar2) {
    plVar6 = (long *)(param_4 + (long)(param_5 + 1) * 8);
    do {
      while( true ) {
        param_5 = param_5 + 1;
        if (0 < (int)uVar5) break;
        iVar1 = FUN_0099f3fc(param_1,param_2,uVar5,1);
        if (iVar1 == 0) {
          return 0xffffffff;
        }
        param_2 = *(long *)(param_1 + 0x10);
        uVar4 = *(int *)(param_1 + 0x18) - 1;
        uVar5 = (ulong)uVar4;
        lVar3 = *plVar6;
        uVar2 = param_2 >> (uVar5 & 0x3f) & 1U | uVar2 << 1;
        plVar6 = (long *)(plVar6 + 1);
        if ((long)uVar2 <= lVar3) goto LAB_0099f65c;
      }
      uVar4 = (int)uVar5 - 1;
      uVar5 = (ulong)uVar4;
      lVar3 = *plVar6;
      uVar2 = param_2 >> (uVar5 & 0x3f) & 1U | uVar2 << 1;
      plVar6 = (long *)(plVar6 + 1);
    } while (lVar3 < (long)uVar2);
  }
LAB_0099f65c:
  *(long *)(param_1 + 0x10) = param_2;
  *(uint *)(param_1 + 0x18) = uVar4;
  if (param_5 < 0x11) {
    return (ulong)*(byte *)(*(long *)(param_4 + 0x118) +
                            (long)((int)*(undefined8 *)(param_4 + (long)param_5 * 8 + 0x90) +
                                  (int)uVar2) + 0x11);
  }
  plVar6 = (long *)(*(long **)(param_1 + 0x20));
  lVar3 = *plVar6;
  *(undefined4 *)(lVar3 + 0x28) = 0x79;
  lift_icall((void *)(lVar3 + 8), plVar6,0xffffffff);
  return 0;
}


static lift_fn_register lift_reg_FUN_0099f594(0x89f594UL, (void *)static_cast<ulong (*)(long, long, int, long, int)>(&FUN_0099f594));
