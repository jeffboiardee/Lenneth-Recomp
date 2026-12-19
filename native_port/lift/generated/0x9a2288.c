#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
extern "C" ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5) LIFT_C_LABEL("FUN_0099f594");
// FUN_009a2288 @ 0x9a2288

undefined8 FUN_009a2288(long param_1,long param_2) LIFT_C_LABEL("FUN_009a2288");
undefined8 FUN_009a2288(long param_1,long param_2)

{
  long lVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined8 *puVar7;
  ulong uVar8;
  long lVar9;
  ulong uVar10;
  code *pcVar11;
  uint uVar12;
  uint uVar13;
  undefined8 uVar14;
  long lVar15;
  long lVar16;
  undefined2 *puVar17;
  long lVar18;
  long *plStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  long lStack_18;
  uint uStack_10;
  long lStack_8;
  
  lVar16 = *(long *)(param_1 + 0x270);
  if ((*(int *)(param_1 + 0x174) == 0) || (*(int *)(lVar16 + 0x40) != 0)) {
LAB_009a22c0:
    if (*(int *)(lVar16 + 0x3c) != 0) goto LAB_009a24dc;
  }
  else {
    iVar4 = *(int *)(lVar16 + 0x20);
    lVar9 = *(long *)(param_1 + 0x268);
    iVar6 = iVar4 + 7;
    if (-1 < iVar4) {
      iVar6 = iVar4;
    }
    pcVar11 = (code *)(*(void **)(lVar9 + 0x10));
    *(int *)(lVar9 + 0x24) = *(int *)(lVar9 + 0x24) + (iVar6 >> 3);
    *(undefined4 *)(lVar16 + 0x20) = 0;
    iVar6 = lift_fcall((unsigned long)((unsigned long)pcVar11));
    if (iVar6 == 0) {
      return 0;
    }
    if (0 < *(int *)(param_1 + 0x1c0)) {
      memset((void *)(lVar16 + 0x2c),0,((ulong)(*(int *)(param_1 + 0x1c0) - 1) + 1) * 4);
    }
    uVar2 = *(undefined4 *)(param_1 + 0x174);
    iVar6 = *(int *)(param_1 + 0x23c);
    *(undefined4 *)(lVar16 + 0x28) = 0;
    *(undefined4 *)(lVar16 + 0x40) = uVar2;
    if (iVar6 != 0) goto LAB_009a22c0;
    *(undefined4 *)(lVar16 + 0x3c) = 0;
  }
  puVar7 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  uStack_28 = *puVar7;
  uStack_40 = *(undefined8 *)(lVar16 + 0x28);
  uStack_38 = *(undefined8 *)(lVar16 + 0x30);
  uStack_20 = puVar7[1];
  uStack_30 = *(undefined4 *)(lVar16 + 0x38);
  lVar9 = *(long *)(lVar16 + 0x18);
  uVar12 = *(uint *)(lVar16 + 0x20);
  uVar10 = (ulong)uVar12;
  if (0 < *(int *)(param_1 + 0x1f0)) {
    plStack_48 = (long *)(lVar16 + 0xb0);
    lVar18 = 0;
    lStack_8 = param_1;
    do {
      puVar17 = (undefined2 *)(*(undefined2 **)(param_2 + lVar18 * 8));
      lVar15 = *plStack_48;
      if ((int)uVar10 < 8) {
        iVar6 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,0);
        if (iVar6 == 0) {
          return 0;
        }
        uVar10 = (ulong)uStack_10;
        lVar9 = lStack_18;
        if (7 < (int)uStack_10) goto LAB_009a2344;
        uVar14 = 1;
LAB_009a26bc:
        uVar12 = (decltype(uVar12))FUN_0099f594((long)(&uStack_28), (long)(lVar9), (int)(uVar10), (long)(lVar15), (int)(uVar14));
        if ((int)uVar12 < 0) {
          return 0;
        }
        lVar9 = lStack_18;
        uVar5 = uStack_10;
      }
      else {
LAB_009a2344:
        uVar8 = lVar9 >> ((ulong)((int)uVar10 - 8) & 0x3f) & 0xff;
        iVar6 = *(int *)(lVar15 + (uVar8 + 0x48) * 4);
        if (iVar6 == 0) {
          uVar14 = 9;
          goto LAB_009a26bc;
        }
        uVar12 = (uint)*(byte *)(lVar15 + uVar8 + 0x520);
        uVar5 = (int)uVar10 - iVar6;
      }
      uVar10 = (ulong)uVar5;
      lVar15 = plStack_48[10];
      iVar6 = *(int *)(lVar16 + lVar18 * 4 + 0x150);
      if (iVar6 == 0) {
        if (uVar12 != 0) {
          if ((int)uVar5 < (int)uVar12) {
            iVar6 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,uVar12);
            if (iVar6 == 0) {
              return 0;
            }
            lVar9 = lStack_18;
            uVar5 = uStack_10;
          }
          uVar10 = (ulong)(uVar5 - uVar12);
        }
LAB_009a25d8:
        iVar4 = 1;
LAB_009a25dc:
        if ((int)uVar10 < 8) goto LAB_009a2638;
        do {
          uVar8 = lVar9 >> ((ulong)((int)uVar10 - 8) & 0x3f) & 0xff;
          iVar6 = *(int *)(lVar15 + (uVar8 + 0x48) * 4);
          if (iVar6 == 0) {
            uVar14 = 9;
            goto LAB_009a2698;
          }
          uVar5 = (uint)*(byte *)(lVar15 + uVar8 + 0x520);
          uVar12 = (int)uVar10 - iVar6;
          while( true ) {
            uVar10 = (ulong)uVar12;
            uVar13 = uVar5 & 0xf;
            if ((uVar5 & 0xf) == 0) {
              if ((int)uVar5 >> 4 != 0xf) goto LAB_009a248c;
              iVar4 = iVar4 + 0xf;
            }
            else {
              iVar4 = iVar4 + ((int)uVar5 >> 4);
              if ((int)uVar12 < (int)uVar13) {
                iVar6 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,uVar13);
                if (iVar6 == 0) {
                  return 0;
                }
                lVar9 = lStack_18;
                uVar12 = uStack_10;
              }
              uVar10 = (ulong)(uVar12 - uVar13);
            }
            iVar4 = iVar4 + 1;
            if (0x3f < iVar4) goto LAB_009a248c;
            if (7 < (int)uVar10) break;
LAB_009a2638:
            iVar6 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,0);
            if (iVar6 == 0) {
              return 0;
            }
            uVar10 = (ulong)uStack_10;
            lVar9 = lStack_18;
            if (7 < (int)uStack_10) break;
            uVar14 = 1;
LAB_009a2698:
            uVar5 = (decltype(uVar5))FUN_0099f594((long)(&uStack_28), (long)(lVar9), (int)(uVar10), (long)(lVar15), (int)(uVar14));
            if ((int)uVar5 < 0) {
              return 0;
            }
            lVar9 = lStack_18;
            uVar12 = uStack_10;
          }
        } while( true );
      }
      uVar13 = 0;
      if (uVar12 != 0) {
        if ((int)uVar5 < (int)uVar12) {
          iVar4 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,uVar12);
          if (iVar4 == 0) {
            return 0;
          }
          lVar9 = lStack_18;
          uVar5 = uStack_10;
        }
        uVar10 = (ulong)(uVar5 - uVar12);
        uVar5 = *(uint *)(&DAT_00a6af50 + (long)(int)uVar12 * 4) & (uint)(lVar9 >> (uVar10 & 0x3f));
        uVar13 = uVar5 - *(uint *)(&DAT_00a6af50 + (long)(int)uVar12 * 4);
        if (*(int *)(&DAT_00a6af50 + (long)(int)(uVar12 - 1) * 4) < (int)uVar5) {
          uVar13 = uVar5;
        }
      }
      lVar1 = (long)*(int *)(param_1 + lVar18 * 4 + 500) * 4;
      iVar4 = uVar13 + *(int *)((long)&uStack_40 + lVar1 + 4);
      *(int *)((long)&uStack_40 + lVar1 + 4) = iVar4;
      *puVar17 = (short)iVar4;
      if (iVar6 < 2) goto LAB_009a25d8;
      iVar4 = 1;
LAB_009a2430:
      do {
        if ((int)uVar10 < 8) {
          iVar3 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,0);
          if (iVar3 == 0) {
            return 0;
          }
          uVar10 = (ulong)uStack_10;
          lVar9 = lStack_18;
          if (7 < (int)uStack_10) goto LAB_009a2438;
          uVar12 = (decltype(uVar12))FUN_0099f594((long)(&uStack_28), (long)(lStack_18), (int)(uVar10), (long)(lVar15), (int)(1));
          if ((int)uVar12 < 0) {
            return 0;
          }
LAB_009a2520:
          lVar9 = lStack_18;
          uVar5 = uStack_10;
        }
        else {
LAB_009a2438:
          uVar8 = lVar9 >> ((ulong)((int)uVar10 - 8) & 0x3f) & 0xff;
          iVar3 = *(int *)(lVar15 + (uVar8 + 0x48) * 4);
          if (iVar3 == 0) {
            uVar12 = (decltype(uVar12))FUN_0099f594((long)(&uStack_28), (long)(lVar9), (int)(uVar10), (long)(lVar15), (int)(9));
            if ((int)uVar12 < 0) {
              return 0;
            }
            goto LAB_009a2520;
          }
          uVar12 = (uint)*(byte *)(lVar15 + uVar8 + 0x520);
          uVar5 = (int)uVar10 - iVar3;
        }
        uVar10 = (ulong)uVar5;
        uVar13 = uVar12 & 0xf;
        if ((uVar12 & 0xf) == 0) {
          if ((int)uVar12 >> 4 != 0xf) goto LAB_009a248c;
          iVar4 = iVar4 + 0x10;
          if (iVar6 <= iVar4) break;
          goto LAB_009a2430;
        }
        iVar3 = iVar4 + ((int)uVar12 >> 4);
        if ((int)uVar5 < (int)uVar13) {
          iVar4 = FUN_0099f3fc(&uStack_28,lVar9,uVar10,uVar13);
          if (iVar4 == 0) {
            return 0;
          }
          lVar9 = lStack_18;
          uVar5 = uStack_10;
        }
        uVar10 = (ulong)(uVar5 - uVar13);
        iVar4 = iVar3 + 1;
        uVar12 = *(uint *)(&DAT_00a6af50 + (long)(int)uVar13 * 4) & (uint)(lVar9 >> (uVar10 & 0x3f))
        ;
        uVar5 = uVar12 - *(uint *)(&DAT_00a6af50 + (long)(int)uVar13 * 4);
        if (*(int *)(&DAT_00a6af50 + (long)(int)(uVar13 - 1) * 4) < (int)uVar12) {
          uVar5 = uVar12;
        }
        puVar17[*(int *)((*(unsigned char **)&PTR_jpeg_natural_order_00bc1ef8) + (long)iVar3 * 4)] = (short)uVar5;
      } while (iVar4 < iVar6);
      if (iVar4 < 0x40) goto LAB_009a25dc;
LAB_009a248c:
      uVar12 = (uint)uVar10;
      iVar6 = (int)lVar18;
      lVar18 = lVar18 + 1;
      plStack_48 = (long *)(plStack_48 + 1);
    } while (iVar6 + 1 < *(int *)(param_1 + 0x1f0));
    puVar7 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  }
  *puVar7 = (undefined8)(uStack_28);
  puVar7[1] = (undefined8)(uStack_20);
  *(uint *)(lVar16 + 0x20) = uVar12;
  *(long *)(lVar16 + 0x18) = lVar9;
  *(undefined4 *)(lVar16 + 0x38) = uStack_30;
  *(undefined8 *)(lVar16 + 0x28) = uStack_40;
  *(undefined8 *)(lVar16 + 0x30) = uStack_38;
LAB_009a24dc:
  *(int *)(lVar16 + 0x40) = *(int *)(lVar16 + 0x40) + -1;
  return 1;
}


static lift_fn_register lift_reg_FUN_009a2288(0x8a2288UL, (void *)static_cast<undefined8 (*)(long, long)>(&FUN_009a2288));
