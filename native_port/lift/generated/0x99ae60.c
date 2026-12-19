#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099aa9c(...) LIFT_C_LABEL("FUN_0099aa9c");
extern "C" uint FUN_0099abb4(long *param_1,byte *param_2) LIFT_C_LABEL("FUN_0099abb4");
// FUN_0099ae60 @ 0x99ae60

undefined8 FUN_0099ae60(long *param_1,long param_2) LIFT_C_LABEL("FUN_0099ae60");
undefined8 FUN_0099ae60(long *param_1,long param_2)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  undefined2 *puVar11;
  uint uVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  
  lVar9 = param_1[0x4e];
  if (*(int *)((long)param_1 + 0x174) != 0) {
    iVar3 = *(int *)(lVar9 + 0x4c);
    if (iVar3 == 0) {
      FUN_0099aa9c();
      iVar3 = *(int *)(lVar9 + 0x4c);
    }
    *(int *)(lVar9 + 0x4c) = iVar3 + -1;
  }
  if ((*(int *)(lVar9 + 0x28) != -1) && (lVar7 = param_1[0x46], 0 < (int)param_1[0x3e])) {
    lVar10 = 0;
    do {
      lVar8 = (long)*(int *)((long)param_1 + lVar10 * 4 + 500);
      puVar11 = (undefined2 *)(*(undefined2 **)(param_2 + lVar10 * 8));
      lVar15 = lVar9 + lVar8 * 4;
      lVar13 = param_1[lVar8 + 0x39];
      lVar14 = (long)*(int *)(lVar13 + 0x14);
      lVar1 = lVar9 + lVar14 * 8;
      lVar8 = *(long *)(lVar1 + 0x50) + (long)*(int *)(lVar15 + 0x3c);
      iVar3 = FUN_0099abb4((long *)(param_1), (byte *)(lVar8));
      if (iVar3 == 0) {
        iVar3 = *(int *)(lVar15 + 0x2c);
        *(undefined4 *)(lVar15 + 0x3c) = 0;
      }
      else {
        iVar3 = FUN_0099abb4((long *)(param_1), (byte *)(lVar8 + 1));
        lVar8 = lVar8 + (long)iVar3 + 2;
        uVar5 = (decltype(uVar5))FUN_0099abb4((long *)(param_1), (byte *)(lVar8));
        if (uVar5 != 0) {
          lVar8 = *(long *)(lVar1 + 0x50) + 0x14;
          while (iVar4 = FUN_0099abb4((long *)(param_1), (byte *)(lVar8)), iVar4 != 0) {
            uVar5 = uVar5 * 2;
            lVar8 = lVar8 + 1;
            if (uVar5 == 0x8000) {
LAB_0099b034:
              lVar7 = *param_1;
              *(undefined4 *)(lVar7 + 0x28) = 0x75;
              lift_icall((void *)(lVar7 + 8), param_1,0xffffffff);
              *(undefined4 *)(lVar9 + 0x28) = 0xffffffff;
              return 1;
            }
          }
        }
        if ((int)uVar5 <
            (int)((1L << ((ulong)*(byte *)((long)param_1 + lVar14 + 0x144) & 0x3f)) >> 1)) {
          *(undefined4 *)(lVar15 + 0x3c) = 0;
        }
        else if ((int)((1L << ((ulong)*(byte *)((long)param_1 + lVar14 + 0x154) & 0x3f)) >> 1) <
                 (int)uVar5) {
          *(int *)(lVar15 + 0x3c) = (iVar3 + 3) * 4;
        }
        else {
          *(int *)(lVar15 + 0x3c) = (iVar3 + 1) * 4;
        }
        uVar12 = uVar5;
        while (uVar5 = (int)uVar5 >> 1, uVar5 != 0) {
          iVar4 = FUN_0099abb4((long *)(param_1), (byte *)(lVar8 + 0xe));
          uVar2 = uVar12 | uVar5;
          if (iVar4 == 0) {
            uVar2 = uVar12;
          }
          uVar12 = uVar2;
        }
        iVar3 = (uVar12 + 1 ^ -(uint)(iVar3 != 0)) + (uint)(iVar3 != 0) + *(int *)(lVar15 + 0x2c);
        *(int *)(lVar15 + 0x2c) = iVar3;
      }
      lVar8 = param_1[0x47];
      *puVar11 = (short)iVar3;
      if ((int)lVar8 != 0) {
        lVar8 = (long)*(int *)(lVar13 + 0x18);
        iVar3 = 0;
        do {
          lVar1 = lVar9 + lVar8 * 8;
          lVar15 = *(long *)(lVar1 + 0xd0) + (long)(iVar3 * 3);
          iVar4 = FUN_0099abb4((long *)(param_1), (byte *)(lVar15));
          if (iVar4 != 0) break;
          while( true ) {
            iVar3 = iVar3 + 1;
            iVar4 = FUN_0099abb4((long *)(param_1), (byte *)(lVar15 + 1));
            if (iVar4 != 0) break;
            lVar15 = lVar15 + 3;
            if ((int)param_1[0x47] <= iVar3) goto LAB_0099b034;
          }
          lVar15 = lVar15 + 2;
          iVar4 = FUN_0099abb4((long *)(param_1), (byte *)(lVar9 + 0x150));
          uVar5 = (decltype(uVar5))FUN_0099abb4((long *)(param_1), (byte *)(lVar15));
          if ((uVar5 != 0) && (iVar6 = FUN_0099abb4((long *)(param_1), (byte *)(lVar15)), iVar6 != 0)) {
            uVar5 = uVar5 << 1;
            lVar15 = 0xbd;
            if ((int)(uint)*(byte *)((long)param_1 + lVar8 + 0x164) < iVar3) {
              lVar15 = 0xd9;
            }
            lVar15 = *(long *)(lVar1 + 0xd0) + lVar15;
            while (iVar6 = FUN_0099abb4((long *)(param_1), (byte *)(lVar15)), iVar6 != 0) {
              uVar5 = uVar5 * 2;
              lVar15 = lVar15 + 1;
              if (uVar5 == 0x8000) goto LAB_0099b034;
            }
          }
          uVar12 = uVar5;
          while (uVar5 = (int)uVar5 >> 1, uVar5 != 0) {
            iVar6 = FUN_0099abb4((long *)(param_1), (byte *)(lVar15 + 0xe));
            uVar2 = uVar12 | uVar5;
            if (iVar6 == 0) {
              uVar2 = uVar12;
            }
            uVar12 = uVar2;
          }
          lVar15 = param_1[0x47];
          puVar11[*(int *)(lVar7 + (long)iVar3 * 4)] =
               ((short)uVar12 + 1U ^ -(ushort)(iVar4 != 0)) + (ushort)(iVar4 != 0);
        } while (iVar3 < (int)lVar15);
      }
      iVar3 = (int)lVar10;
      lVar10 = lVar10 + 1;
    } while (iVar3 + 1 < (int)param_1[0x3e]);
  }
  return 1;
}


static lift_fn_register lift_reg_FUN_0099ae60(0x89ae60UL, (void *)static_cast<undefined8 (*)(long *, long)>(&FUN_0099ae60));
