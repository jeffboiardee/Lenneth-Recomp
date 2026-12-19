#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099aa9c(...) LIFT_C_LABEL("FUN_0099aa9c");
extern "C" uint FUN_0099abb4(long *param_1,byte *param_2) LIFT_C_LABEL("FUN_0099abb4");
// FUN_0099b1f0 @ 0x99b1f0

undefined8 FUN_0099b1f0(long *param_1,long *param_2) LIFT_C_LABEL("FUN_0099b1f0");
undefined8 FUN_0099b1f0(long *param_1,long *param_2)

{
  short *psVar1;
  short sVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  long lVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  short local_c;
  
  lVar11 = param_1[0x4e];
  if (*(int *)((long)param_1 + 0x174) != 0) {
    iVar6 = *(int *)(lVar11 + 0x4c);
    if (iVar6 == 0) {
      FUN_0099aa9c();
      iVar6 = *(int *)(lVar11 + 0x4c);
    }
    *(int *)(lVar11 + 0x4c) = iVar6 + -1;
  }
  if (*(int *)(lVar11 + 0x28) != -1) {
    uVar3 = *(uint *)(param_1 + 0x45);
    lVar12 = param_1[0x46];
    iVar6 = *(int *)(param_1[0x39] + 0x18);
    iVar10 = (int)param_1[0x44];
    lVar14 = *param_2;
    piVar8 = (int *)(lVar12 + (long)iVar10 * 4);
    do {
      iVar7 = *piVar8;
      piVar8 = (int *)(piVar8 + -1);
      if (*(short *)(lVar14 + (long)iVar7 * 2) != 0) break;
      iVar10 = iVar10 + -1;
    } while (iVar10 != 0);
    iVar7 = *(int *)((long)param_1 + 0x21c) + -1;
    do {
      while( true ) {
        lVar9 = *(long *)(lVar11 + ((long)iVar6 + 0x1a) * 8) + (long)(iVar7 * 3);
        if ((iVar10 <= iVar7) && (iVar5 = FUN_0099abb4((long *)(param_1), (byte *)(lVar9)), iVar5 != 0)) {
          return 1;
        }
        lVar13 = lVar12 + (long)iVar7 * 4;
        while( true ) {
          piVar8 = (int *)(lVar13 + 4);
          psVar1 = (short *)(lVar14 + (long)*piVar8 * 2);
          iVar7 = iVar7 + 1;
          lVar13 = lVar13 + 4;
          sVar2 = (short)(1 << (ulong)(uVar3 & 0x1f));
          local_c = (short)(-1 << (ulong)(uVar3 & 0x1f));
          if (*(short *)(lVar14 + (long)*piVar8 * 2) != 0) break;
          iVar5 = FUN_0099abb4((long *)(param_1), (byte *)(lVar9 + 1));
          lVar9 = lVar9 + 3;
          if (iVar5 != 0) {
            iVar5 = FUN_0099abb4((long *)(param_1), (byte *)(lVar11 + 0x150));
            if (iVar5 != 0) {
              sVar2 = local_c;
            }
            *psVar1 = sVar2;
            iVar5 = (int)param_1[0x44];
            goto joined_r0x0099b31c;
          }
          if ((int)param_1[0x44] <= iVar7) {
            lVar12 = *param_1;
            *(undefined4 *)(lVar12 + 0x28) = 0x75;
            lift_icall((void *)(lVar12 + 8), param_1,0xffffffff);
            *(undefined4 *)(lVar11 + 0x28) = 0xffffffff;
            return 1;
          }
        }
        iVar5 = FUN_0099abb4((long *)(param_1), (byte *)(lVar9 + 2));
        if (iVar5 != 0) break;
LAB_0099b314:
        iVar5 = (int)param_1[0x44];
joined_r0x0099b31c:
        if (iVar5 <= iVar7) {
          return 1;
        }
      }
      sVar4 = *psVar1;
      if (-1 < sVar4) {
        *psVar1 = sVar4 + sVar2;
        goto LAB_0099b314;
      }
      *psVar1 = sVar4 + local_c;
    } while (iVar7 < (int)param_1[0x44]);
  }
  return 1;
}


static lift_fn_register lift_reg_FUN_0099b1f0(0x89b1f0UL, (void *)static_cast<undefined8 (*)(long *, long *)>(&FUN_0099b1f0));
