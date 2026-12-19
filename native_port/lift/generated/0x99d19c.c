#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099d19c @ 0x99d19c

void FUN_0099d19c(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5) LIFT_C_LABEL("FUN_0099d19c");
void FUN_0099d19c(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5)

{
  uint uVar1;
  byte bVar2;
  undefined8 *puVar3;
  long lVar4;
  long lVar5;
  undefined1 *puVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  
  lVar4 = *(long *)(param_1 + 0x288);
  uVar1 = *(uint *)(param_1 + 0x88);
  lVar7 = *(long *)(param_1 + 0x1b8);
  lVar15 = *(long *)(lVar4 + 0x10);
  lVar14 = *(long *)(lVar4 + 0x18);
  lVar13 = *(long *)(lVar4 + 0x20);
  lVar4 = *(long *)(lVar4 + 0x28);
  do {
    param_5 = param_5 + -1;
    puVar3 = (undefined8 *)(param_4);
    if (param_5 < 0) {
      return;
    }
    while( true ) {
      lVar5 = 0;
      lVar11 = *(long *)(param_2[1] + (ulong)param_3 * 8);
      lVar12 = *(long *)(*param_2 + (ulong)param_3 * 8);
      lVar10 = *(long *)(param_2[2] + (ulong)param_3 * 8);
      param_3 = param_3 + 1;
      param_4 = puVar3 + 1;
      puVar6 = (undefined1 *)*puVar3;
      if (uVar1 == 0) break;
      do {
        uVar9 = (ulong)*(byte *)(lVar10 + lVar5);
        bVar2 = *(byte *)(lVar12 + lVar5);
        uVar8 = (ulong)*(byte *)(lVar11 + lVar5);
        lVar5 = lVar5 + 1;
        *puVar6 = *(undefined1 *)(lVar7 + (int)((uint)bVar2 + *(int *)(lVar15 + uVar9 * 4)));
        puVar6[1] = *(undefined1 *)
                     (lVar7 + (int)((uint)bVar2 +
                                   (int)((ulong)(*(long *)(lVar4 + uVar8 * 8) +
                                                *(long *)(lVar13 + uVar9 * 8)) >> 0x10)));
        puVar6[2] = *(undefined1 *)(lVar7 + (int)((uint)bVar2 + *(int *)(lVar14 + uVar8 * 4)));
        puVar6 = (undefined1 *)(puVar6 + 3);
      } while ((uint)lVar5 < uVar1);
      param_5 = param_5 + -1;
      puVar3 = (undefined8 *)(param_4);
      if (param_5 < 0) {
        return;
      }
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_0099d19c(0x89d19cUL, (void *)static_cast<void (*)(long, long *, uint, undefined8 *, int)>(&FUN_0099d19c));
