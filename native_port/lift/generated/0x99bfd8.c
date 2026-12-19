#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099bfd8 @ 0x99bfd8

ulong FUN_0099bfd8(long param_1,long *param_2) LIFT_C_LABEL("FUN_0099bfd8");
ulong FUN_0099bfd8(long param_1,long *param_2)

{
  int iVar1;
  uint uVar2;
  ulong uVar3;
  int iVar4;
  long lVar5;
  code *pcVar6;
  uint uVar7;
  long lVar8;
  uint uVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  undefined8 *puStack_18;
  long *plStack_10;
  
  iVar1 = *(int *)(param_1 + 0x1b0);
  lVar12 = *(long *)(param_1 + 0x250);
  while ((*(int *)(param_1 + 0xac) < *(int *)(param_1 + 0xb4) ||
         ((uVar7 = *(uint *)(param_1 + 0xb8), *(int *)(param_1 + 0xac) == *(int *)(param_1 + 0xb4)
          && (*(uint *)(param_1 + 0xb0) <= uVar7))))) {
    uVar3 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 0x260)), param_1);
    if ((int)uVar3 == 0) {
      return uVar3;
    }
  }
  iVar4 = *(int *)(param_1 + 0x38);
  lVar13 = *(long *)(param_1 + 0x130);
  if (0 < iVar4) {
    puStack_18 = (undefined8 *)(lVar12 + 0x88);
    iVar10 = 0;
    plStack_10 = (long *)(param_2);
    do {
      if (*(int *)(lVar13 + 0x34) != 0) {
        lVar12 = lift_icall((void *)(*(long *)(param_1 + 8) + 0x40), param_1,*puStack_18,*(int *)(lVar13 + 0xc) * uVar7,
                            *(int *)(lVar13 + 0xc),0);
        uVar7 = *(uint *)(param_1 + 0xb8);
        if (uVar7 < iVar1 - 1U) {
          uVar9 = *(uint *)(lVar13 + 0xc);
        }
        else {
          uVar2 = *(uint *)(lVar13 + 0xc);
          uVar9 = 0;
          if (uVar2 != 0) {
            uVar9 = *(uint *)(lVar13 + 0x20) / uVar2;
          }
          uVar9 = *(uint *)(lVar13 + 0x20) - uVar9 * uVar2;
          if (uVar9 == 0) {
            uVar9 = uVar2;
          }
        }
        pcVar6 = (code *)(*(void **)(*(long *)(param_1 + 0x278) + (long)iVar10 * 8 + 8));
        lVar5 = *plStack_10;
        if (0 < (int)uVar9) {
          uVar7 = *(uint *)(lVar13 + 0x1c);
          lVar8 = 0;
          do {
            if (uVar7 != 0) {
              iVar4 = 0;
              uVar2 = 0;
              lVar11 = *(long *)(lVar12 + lVar8 * 8);
              do {
                uVar2 = uVar2 + 1;
                lift_fcall((unsigned long)((unsigned long)pcVar6), param_1,lVar13,lVar11,lVar5,iVar4);
                uVar7 = *(uint *)(lVar13 + 0x1c);
                iVar4 = iVar4 + *(int *)(lVar13 + 0x24);
                lVar11 = lVar11 + 0x80;
              } while (uVar2 < uVar7);
            }
            lVar8 = lVar8 + 1;
            lVar5 = lVar5 + (long)*(int *)(lVar13 + 0x28) * 8;
          } while ((int)lVar8 < (int)uVar9);
          uVar7 = *(uint *)(param_1 + 0xb8);
        }
        iVar4 = *(int *)(param_1 + 0x38);
      }
      iVar10 = iVar10 + 1;
      lVar13 = lVar13 + 0x60;
      plStack_10 = (long *)(plStack_10 + 1);
      puStack_18 = (undefined8 *)(puStack_18 + 1);
    } while (iVar10 < iVar4);
  }
  *(uint *)(param_1 + 0xb8) = uVar7 + 1;
  uVar2 = 3;
  if (*(uint *)(param_1 + 0x1b0) <= uVar7 + 1) {
    uVar2 = 4;
  }
  return (ulong)uVar2;
}


static lift_fn_register lift_reg_FUN_0099bfd8(0x89bfd8UL, (void *)static_cast<ulong (*)(long, long *)>(&FUN_0099bfd8));
