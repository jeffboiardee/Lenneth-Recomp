#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099dba8 @ 0x99dba8

void FUN_0099dba8(long param_1,long param_2,uint param_3,long *param_4,int param_5) LIFT_C_LABEL("FUN_0099dba8");
void FUN_0099dba8(long param_1,long param_2,uint param_3,long *param_4,int param_5)

{
  undefined1 *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  long lVar5;
  undefined1 *puVar6;
  long lVar7;
  long lVar8;
  
  iVar3 = *(int *)(param_1 + 0x38);
  uVar4 = *(uint *)(param_1 + 0x88);
  if (0 < param_5) {
    uVar2 = param_3 + param_5;
    do {
      if (0 < iVar3) {
        lVar8 = 0;
        do {
          lVar5 = 0;
          lVar7 = *(long *)(*(long *)(param_2 + lVar8 * 8) + (ulong)param_3 * 8);
          puVar6 = (undefined1 *)(*param_4 + lVar8);
          if (uVar4 != 0) {
            do {
              puVar1 = (undefined1 *)(lVar7 + lVar5);
              lVar5 = lVar5 + 1;
              *puVar6 = *puVar1;
              puVar6 = (undefined1 *)(puVar6 + iVar3);
            } while ((uint)lVar5 < uVar4);
          }
          lVar8 = lVar8 + 1;
        } while ((int)lVar8 < iVar3);
      }
      param_3 = param_3 + 1;
      param_4 = param_4 + 1;
    } while (param_3 != uVar2);
  }
  return;
}


static lift_fn_register lift_reg_FUN_0099dba8(0x89dba8UL, (void *)static_cast<void (*)(long, long, uint, long *, int)>(&FUN_0099dba8));
