#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099d784 @ 0x99d784

void FUN_0099d784(long param_1,long *param_2,uint param_3,long *param_4,int param_5) LIFT_C_LABEL("FUN_0099d784");
void FUN_0099d784(long param_1,long *param_2,uint param_3,long *param_4,int param_5)

{
  uint uVar1;
  byte bVar2;
  long *plVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  
  uVar1 = *(uint *)(param_1 + 0x88);
  lVar5 = *(long *)(*(long *)(param_1 + 0x288) + 0x30);
  do {
    param_5 = param_5 + -1;
    plVar3 = (long *)(param_4);
    if (param_5 < 0) {
      return;
    }
    while( true ) {
      lVar4 = 0;
      lVar9 = *(long *)(*param_2 + (ulong)param_3 * 8);
      lVar8 = *(long *)(param_2[1] + (ulong)param_3 * 8);
      lVar7 = *(long *)(param_2[2] + (ulong)param_3 * 8);
      param_3 = param_3 + 1;
      param_4 = plVar3 + 1;
      lVar6 = *plVar3;
      if (uVar1 == 0) break;
      do {
        bVar2 = *(byte *)(lVar8 + lVar4);
        *(char *)(lVar6 + lVar4) =
             (char)((ulong)(*(long *)(lVar5 + (long)(int)(((uint)*(byte *)(lVar9 + lVar4) +
                                                          (uint)(ulong)bVar2) - 0x80 & 0xff) * 8) +
                            *(long *)(lVar5 + (ulong)bVar2 * 8 + 0x800) +
                           *(long *)(lVar5 + (ulong)(byte)(*(char *)(lVar7 + lVar4) + bVar2 + 0x80)
                                             * 8 + 0x1000)) >> 0x10);
        lVar4 = lVar4 + 1;
      } while ((uint)lVar4 < uVar1);
      param_5 = param_5 + -1;
      plVar3 = (long *)(param_4);
      if (param_5 < 0) {
        return;
      }
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_0099d784(0x89d784UL, (void *)static_cast<void (*)(long, long *, uint, long *, int)>(&FUN_0099d784));
