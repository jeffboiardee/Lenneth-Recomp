#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099cb78 @ 0x99cb78

undefined8 FUN_0099cb78(long param_1,long param_2) LIFT_C_LABEL("FUN_0099cb78");
undefined8 FUN_0099cb78(long param_1,long param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  long lVar8;
  code *pcVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  undefined8 *puVar14;
  undefined8 *puVar13;
  uint uStack_28;
  int iStack_24;
  long *plStack_20;
  int iStack_10;
  int iStack_8;
  
  lVar11 = *(long *)(param_1 + 0x250);
  uVar3 = *(int *)(param_1 + 0x1e8) - 1;
  uVar6 = *(uint *)(param_1 + 0x1b0);
  iStack_10 = *(int *)(lVar11 + 0x2c);
  iVar4 = *(int *)(lVar11 + 0x30);
  if (iStack_10 < iVar4) {
    uStack_28 = *(uint *)(lVar11 + 0x28);
    if (uVar3 < uStack_28) goto LAB_0099cc80;
    do {
      do {
        if (*(int *)(param_1 + 0x238) == 0) {
          iVar4 = lift_icall((void *)(*(long *)(param_1 + 0x270) + 8), param_1,lVar11 + 0x38);
        }
        else {
          memset(*(void **)(lVar11 + 0x38),0,(long)*(int *)(param_1 + 0x1f0) << 7);
          iVar4 = lift_icall((void *)(*(long *)(param_1 + 0x270) + 8), param_1,lVar11 + 0x38);
        }
        if (iVar4 == 0) {
          *(int *)(lVar11 + 0x2c) = iStack_10;
          *(uint *)(lVar11 + 0x28) = uStack_28;
          return 0;
        }
        iVar4 = *(int *)(param_1 + 0x1c0);
        if (0 < iVar4) {
          plStack_20 = (long *)(param_1 + 0x1c8);
          iStack_24 = 0;
          iVar10 = 0;
          do {
            lVar12 = *plStack_20;
            if (*(int *)(lVar12 + 0x34) == 0) {
              iVar10 = iVar10 + *(int *)(lVar12 + 0x40);
            }
            else {
              pcVar9 = (code *)(*(void **)(*(long *)(param_1 + 0x278) + (long)*(int *)(lVar12 + 4) * 8 + 8));
              if (uStack_28 < uVar3) {
                iStack_8 = *(int *)(lVar12 + 0x38);
              }
              else {
                iStack_8 = *(int *)(lVar12 + 0x48);
              }
              iVar5 = *(int *)(lVar12 + 0x28);
              iVar2 = *(int *)(lVar12 + 0x44);
              iVar7 = *(int *)(lVar12 + 0x3c);
              lVar8 = *(long *)(param_2 + (long)*(int *)(lVar12 + 4) * 8) +
                      (long)(iVar5 * iStack_10) * 8;
              if (0 < iVar7) {
                iVar4 = 0;
                do {
                  if (((*(uint *)(param_1 + 0xb0) < uVar6 - 1) ||
                      (iStack_10 + iVar4 < *(int *)(lVar12 + 0x4c))) && (0 < iStack_8)) {
                    puVar13 = (undefined8 *)(lVar11 + ((long)iVar10 + 7) * 8);
                    iVar5 = uStack_28 * iVar2;
                    do {
                      puVar14 = (undefined8 *)(puVar13 + 1);
                      lift_fcall((unsigned long)((unsigned long)pcVar9), param_1,lVar12,*puVar13,lVar8,iVar5);
                      iVar5 = iVar5 + *(int *)(lVar12 + 0x24);
                      puVar13 = (undefined8 *)(puVar14);
                    } while (puVar14 !=
                             (undefined8 *)(lVar11 + ((long)iVar10 + (ulong)(iStack_8 - 1) + 8) * 8)
                            );
                    iVar7 = *(int *)(lVar12 + 0x3c);
                    iVar5 = *(int *)(lVar12 + 0x28);
                  }
                  iVar1 = iVar4 + 1;
                  lVar8 = lVar8 + (long)iVar5 * 8;
                  iVar10 = iVar10 + *(int *)(lVar12 + 0x38);
                  iVar4 = iVar4 + 1;
                } while (iVar1 < iVar7);
                iVar4 = *(int *)(param_1 + 0x1c0);
              }
            }
            iStack_24 = iStack_24 + 1;
            plStack_20 = (long *)(plStack_20 + 1);
          } while (iStack_24 < iVar4);
        }
        uStack_28 = uStack_28 + 1;
      } while (uStack_28 <= uVar3);
      iVar4 = *(int *)(lVar11 + 0x30);
LAB_0099cc80:
      *(undefined4 *)(lVar11 + 0x28) = 0;
      iStack_10 = iStack_10 + 1;
      uStack_28 = 0;
    } while (iStack_10 < iVar4);
    uVar6 = *(uint *)(param_1 + 0x1b0);
  }
  uVar3 = *(int *)(param_1 + 0xb0) + 1;
  *(uint *)(param_1 + 0xb0) = uVar3;
  *(int *)(param_1 + 0xb8) = *(int *)(param_1 + 0xb8) + 1;
  if (uVar6 <= uVar3) {
    lift_icall((void *)(*(long *)(param_1 + 0x260) + 0x18), param_1);
    return 4;
  }
  lVar11 = *(long *)(param_1 + 0x250);
  if (*(int *)(param_1 + 0x1c0) < 2) {
    if (uVar3 < uVar6 - 1) {
      *(undefined4 *)(lVar11 + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x1c8) + 0xc);
    }
    else {
      *(undefined4 *)(lVar11 + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x1c8) + 0x4c);
    }
  }
  else {
    *(undefined4 *)(lVar11 + 0x30) = 1;
  }
  *(undefined4 *)(lVar11 + 0x28) = 0;
  *(undefined4 *)(lVar11 + 0x2c) = 0;
  return 3;
}


static lift_fn_register lift_reg_FUN_0099cb78(0x89cb78UL, (void *)static_cast<undefined8 (*)(long, long)>(&FUN_0099cb78));
