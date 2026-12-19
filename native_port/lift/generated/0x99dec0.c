#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099dec0 @ 0x99dec0

void FUN_0099dec0(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5) LIFT_C_LABEL("FUN_0099dec0");
void FUN_0099dec0(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5)

{
  undefined1 *puVar1;
  uint uVar2;
  byte bVar3;
  undefined8 *puVar4;
  long lVar5;
  long lVar6;
  undefined1 *puVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  ulong uVar16;
  ulong uVar17;
  
  lVar5 = *(long *)(param_1 + 0x288);
  uVar2 = *(uint *)(param_1 + 0x88);
  lVar8 = *(long *)(param_1 + 0x1b8);
  lVar15 = *(long *)(lVar5 + 0x10);
  lVar14 = *(long *)(lVar5 + 0x18);
  lVar13 = *(long *)(lVar5 + 0x20);
  lVar5 = *(long *)(lVar5 + 0x28);
  do {
    param_5 = param_5 + -1;
    puVar4 = (undefined8 *)(param_4);
    if (param_5 < 0) {
      return;
    }
    while( true ) {
      lVar6 = 0;
      lVar12 = *(long *)(*param_2 + (ulong)param_3 * 8);
      lVar10 = *(long *)(param_2[2] + (ulong)param_3 * 8);
      lVar11 = *(long *)(param_2[1] + (ulong)param_3 * 8);
      lVar9 = *(long *)(param_2[3] + (ulong)param_3 * 8);
      param_3 = param_3 + 1;
      param_4 = puVar4 + 1;
      puVar7 = (undefined1 *)*puVar4;
      if (uVar2 == 0) break;
      do {
        uVar17 = (ulong)*(byte *)(lVar10 + lVar6);
        bVar3 = *(byte *)(lVar12 + lVar6);
        uVar16 = (ulong)*(byte *)(lVar11 + lVar6);
        *puVar7 = *(undefined1 *)
                   (lVar8 + (int)(0xff - ((uint)bVar3 + *(int *)(lVar15 + uVar17 * 4))));
        puVar7[1] = *(undefined1 *)
                     (lVar8 + (int)(0xff - ((uint)bVar3 +
                                           (int)((ulong)(*(long *)(lVar5 + uVar16 * 8) +
                                                        *(long *)(lVar13 + uVar17 * 8)) >> 0x10))));
        puVar7[2] = *(undefined1 *)
                     (lVar8 + (int)(0xff - ((uint)bVar3 + *(int *)(lVar14 + uVar16 * 4))));
        puVar1 = (undefined1 *)(lVar9 + lVar6);
        lVar6 = lVar6 + 1;
        puVar7[3] = *puVar1;
        puVar7 = (undefined1 *)(puVar7 + 4);
      } while ((uint)lVar6 < uVar2);
      param_5 = param_5 + -1;
      puVar4 = (undefined8 *)(param_4);
      if (param_5 < 0) {
        return;
      }
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_0099dec0(0x89dec0UL, (void *)static_cast<void (*)(long, long *, uint, undefined8 *, int)>(&FUN_0099dec0));
