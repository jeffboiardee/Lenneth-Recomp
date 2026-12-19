#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Random @ 0x5004ec

/* Random(int, int) */

int Random(int param_1,int param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  uint uVar4;
  uint uVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
  uVar5 = param_2 - param_1;
  if (uVar5 != 0) {
    iVar9 = *(int *)lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
    iVar8 = iVar9 + 1;
    *(int *)lift_load(&PTR_gnRandPos_00bc2e68, 0, 8) = iVar8;
    puVar7 = (decltype(puVar7))lift_load(&PTR_gdwRBuf_00bc5678, 0, 8);
    if (0x36 < iVar9) {
      puVar3 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa0);
      uVar21 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xb8);
      uVar20 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xb0);
      puVar1 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x24);
      iVar8 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 4) -
              (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x80);
      iVar9 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 4) >> 0x20) -
              (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x80) >> 0x20);
      iVar10 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc) -
               (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x88);
      iVar11 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc) >> 0x20) -
               (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x88) >> 0x20);
      uVar23 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 200);
      uVar22 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc0);
      uVar13 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xd8);
      uVar12 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xd0);
      iVar14 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x14) -
               (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x90);
      iVar15 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x14) >> 0x20) -
               (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x90) >> 0x20);
      iVar16 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x1c) -
               (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x98);
      iVar17 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x1c) >> 0x20) -
               (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x98) >> 0x20);
      uVar19 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x5c);
      uVar18 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x54);
      puVar2 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x24);
      *(ulong *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) =
           CONCAT44((int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) >> 0x20) -
                    (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa8) >> 0x20),
                    (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) -
                    (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa8));
      *puVar2 = CONCAT44((int)((ulong)*puVar1 >> 0x20) - (int)((ulong)*puVar3 >> 0x20),
                         (int)*puVar1 - (int)*puVar3);
      *(ulong *)(puVar7 + 0x1c) = CONCAT44(iVar17,iVar16);
      *(ulong *)(puVar7 + 0x14) = CONCAT44(iVar15,iVar14);
      *(ulong *)(puVar7 + 0x3c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x3c) >> 0x20) -
                    (int)((ulong)uVar21 >> 0x20),(int)*(undefined8 *)(puVar7 + 0x3c) - (int)uVar21);
      *(ulong *)(puVar7 + 0x34) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x34) >> 0x20) -
                    (int)((ulong)uVar20 >> 0x20),(int)*(undefined8 *)(puVar7 + 0x34) - (int)uVar20);
      *(ulong *)(puVar7 + 0xc) = CONCAT44(iVar11,iVar10);
      *(ulong *)(puVar7 + 4) = CONCAT44(iVar9,iVar8);
      iVar8 = (int)*(undefined8 *)(puVar7 + 100) - iVar8;
      iVar9 = (int)((ulong)*(undefined8 *)(puVar7 + 100) >> 0x20) - iVar9;
      iVar10 = (int)*(undefined8 *)(puVar7 + 0x6c) - iVar10;
      iVar11 = (int)((ulong)*(undefined8 *)(puVar7 + 0x6c) >> 0x20) - iVar11;
      *(ulong *)(puVar7 + 0x6c) = CONCAT44(iVar11,iVar10);
      *(ulong *)(puVar7 + 100) = CONCAT44(iVar9,iVar8);
      *(ulong *)(puVar7 + 0x4c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x4c) >> 0x20) -
                    (int)((ulong)uVar23 >> 0x20),(int)*(undefined8 *)(puVar7 + 0x4c) - (int)uVar23);
      *(ulong *)(puVar7 + 0x44) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x44) >> 0x20) -
                    (int)((ulong)uVar22 >> 0x20),(int)*(undefined8 *)(puVar7 + 0x44) - (int)uVar22);
      *(ulong *)(puVar7 + 0x5c) =
           CONCAT44((int)((ulong)uVar19 >> 0x20) - (int)((ulong)uVar13 >> 0x20),
                    (int)uVar19 - (int)uVar13);
      *(ulong *)(puVar7 + 0x54) =
           CONCAT44((int)((ulong)uVar18 >> 0x20) - (int)((ulong)uVar12 >> 0x20),
                    (int)uVar18 - (int)uVar12);
      *(ulong *)(puVar7 + 0x7c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x7c) >> 0x20) - iVar17,
                    (int)*(undefined8 *)(puVar7 + 0x7c) - iVar16);
      *(ulong *)(puVar7 + 0x74) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x74) >> 0x20) - iVar15,
                    (int)*(undefined8 *)(puVar7 + 0x74) - iVar14);
      *(ulong *)(puVar7 + 0xcc) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0xcc) >> 0x20) - iVar11,
                    (int)*(undefined8 *)(puVar7 + 0xcc) - iVar10);
      *(ulong *)(puVar7 + 0xc4) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0xc4) >> 0x20) - iVar9,
                    (int)*(undefined8 *)(puVar7 + 0xc4) - iVar8);
      *(int *)(puVar7 + 0xd4) = *(int *)(puVar7 + 0xd4) - *(int *)(puVar7 + 0x74);
      *(int *)(puVar7 + 0xd8) = *(int *)(puVar7 + 0xd8) - *(int *)(puVar7 + 0x78);
      iVar8 = 1;
      *(ulong *)(puVar7 + 0x8c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x8c) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x2c) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0x8c) - (int)*(undefined8 *)(puVar7 + 0x2c));
      *(ulong *)(puVar7 + 0x84) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x84) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x24) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0x84) - (int)*(undefined8 *)(puVar7 + 0x24));
      *(ulong *)(puVar7 + 0x9c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x9c) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x3c) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0x9c) - (int)*(undefined8 *)(puVar7 + 0x3c));
      *(ulong *)(puVar7 + 0x94) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0x94) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x34) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0x94) - (int)*(undefined8 *)(puVar7 + 0x34));
      *(ulong *)(puVar7 + 0xac) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0xac) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x4c) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0xac) - (int)*(undefined8 *)(puVar7 + 0x4c));
      *(ulong *)(puVar7 + 0xa4) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0xa4) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x44) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0xa4) - (int)*(undefined8 *)(puVar7 + 0x44));
      *(ulong *)(puVar7 + 0xbc) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0xbc) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x5c) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0xbc) - (int)*(undefined8 *)(puVar7 + 0x5c));
      *(ulong *)(puVar7 + 0xb4) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar7 + 0xb4) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar7 + 0x54) >> 0x20),
                    (int)*(undefined8 *)(puVar7 + 0xb4) - (int)*(undefined8 *)(puVar7 + 0x54));
      *(int *)(puVar7 + 0xdc) = *(int *)(puVar7 + 0xdc) - *(int *)(puVar7 + 0x7c);
      *(undefined4 *)puVar6 = 1;
    }
    uVar4 = -uVar5;
    if (-1 < (int)uVar5) {
      uVar4 = uVar5;
    }
    uVar5 = 0;
    if (uVar4 != 0) {
      uVar5 = *(uint *)(puVar7 + (long)iVar8 * 4) / uVar4;
    }
    param_2 = (*(uint *)(puVar7 + (long)iVar8 * 4) - uVar5 * uVar4) + param_1;
  }
  return param_2;
}


static lift_fn_register lift_reg_Random(0x4004ecUL, (void *)static_cast<int (*)(int, int)>(&Random));
