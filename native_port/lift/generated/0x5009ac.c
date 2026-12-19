#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Random @ 0x5009ac

/* Random(unsigned int) */

int Random(uint param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  uint uVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
  iVar7 = 0;
  if (param_1 != 0) {
    iVar8 = *(int *)lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
    iVar7 = iVar8 + 1;
    *(int *)lift_load(&PTR_gnRandPos_00bc2e68, 0, 8) = iVar7;
    puVar6 = (decltype(puVar6))lift_load(&PTR_gdwRBuf_00bc5678, 0, 8);
    if (0x36 < iVar8) {
      puVar3 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa0);
      uVar20 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xb8);
      uVar19 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xb0);
      puVar1 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x24);
      iVar7 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 4) -
              (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x80);
      iVar8 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 4) >> 0x20) -
              (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x80) >> 0x20);
      iVar9 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc) -
              (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x88);
      iVar10 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc) >> 0x20) -
               (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x88) >> 0x20);
      uVar22 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 200);
      uVar21 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc0);
      uVar12 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xd8);
      uVar11 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xd0);
      iVar13 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x14) -
               (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x90);
      iVar14 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x14) >> 0x20) -
               (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x90) >> 0x20);
      iVar15 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x1c) -
               (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x98);
      iVar16 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x1c) >> 0x20) -
               (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x98) >> 0x20);
      uVar18 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x5c);
      uVar17 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x54);
      puVar2 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x24);
      *(ulong *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) =
           CONCAT44((int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) >> 0x20) -
                    (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa8) >> 0x20),
                    (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) -
                    (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa8));
      *puVar2 = CONCAT44((int)((ulong)*puVar1 >> 0x20) - (int)((ulong)*puVar3 >> 0x20),
                         (int)*puVar1 - (int)*puVar3);
      *(ulong *)(puVar6 + 0x1c) = CONCAT44(iVar16,iVar15);
      *(ulong *)(puVar6 + 0x14) = CONCAT44(iVar14,iVar13);
      *(ulong *)(puVar6 + 0x3c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x3c) >> 0x20) -
                    (int)((ulong)uVar20 >> 0x20),(int)*(undefined8 *)(puVar6 + 0x3c) - (int)uVar20);
      *(ulong *)(puVar6 + 0x34) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x34) >> 0x20) -
                    (int)((ulong)uVar19 >> 0x20),(int)*(undefined8 *)(puVar6 + 0x34) - (int)uVar19);
      *(ulong *)(puVar6 + 0xc) = CONCAT44(iVar10,iVar9);
      *(ulong *)(puVar6 + 4) = CONCAT44(iVar8,iVar7);
      iVar7 = (int)*(undefined8 *)(puVar6 + 100) - iVar7;
      iVar8 = (int)((ulong)*(undefined8 *)(puVar6 + 100) >> 0x20) - iVar8;
      iVar9 = (int)*(undefined8 *)(puVar6 + 0x6c) - iVar9;
      iVar10 = (int)((ulong)*(undefined8 *)(puVar6 + 0x6c) >> 0x20) - iVar10;
      *(ulong *)(puVar6 + 0x6c) = CONCAT44(iVar10,iVar9);
      *(ulong *)(puVar6 + 100) = CONCAT44(iVar8,iVar7);
      *(ulong *)(puVar6 + 0x4c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x4c) >> 0x20) -
                    (int)((ulong)uVar22 >> 0x20),(int)*(undefined8 *)(puVar6 + 0x4c) - (int)uVar22);
      *(ulong *)(puVar6 + 0x44) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x44) >> 0x20) -
                    (int)((ulong)uVar21 >> 0x20),(int)*(undefined8 *)(puVar6 + 0x44) - (int)uVar21);
      *(ulong *)(puVar6 + 0x5c) =
           CONCAT44((int)((ulong)uVar18 >> 0x20) - (int)((ulong)uVar12 >> 0x20),
                    (int)uVar18 - (int)uVar12);
      *(ulong *)(puVar6 + 0x54) =
           CONCAT44((int)((ulong)uVar17 >> 0x20) - (int)((ulong)uVar11 >> 0x20),
                    (int)uVar17 - (int)uVar11);
      *(ulong *)(puVar6 + 0x7c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x7c) >> 0x20) - iVar16,
                    (int)*(undefined8 *)(puVar6 + 0x7c) - iVar15);
      *(ulong *)(puVar6 + 0x74) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x74) >> 0x20) - iVar14,
                    (int)*(undefined8 *)(puVar6 + 0x74) - iVar13);
      *(ulong *)(puVar6 + 0xcc) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0xcc) >> 0x20) - iVar10,
                    (int)*(undefined8 *)(puVar6 + 0xcc) - iVar9);
      *(ulong *)(puVar6 + 0xc4) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0xc4) >> 0x20) - iVar8,
                    (int)*(undefined8 *)(puVar6 + 0xc4) - iVar7);
      *(int *)(puVar6 + 0xd4) = *(int *)(puVar6 + 0xd4) - *(int *)(puVar6 + 0x74);
      *(int *)(puVar6 + 0xd8) = *(int *)(puVar6 + 0xd8) - *(int *)(puVar6 + 0x78);
      iVar7 = 1;
      *(ulong *)(puVar6 + 0x8c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x8c) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x2c) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0x8c) - (int)*(undefined8 *)(puVar6 + 0x2c));
      *(ulong *)(puVar6 + 0x84) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x84) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x24) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0x84) - (int)*(undefined8 *)(puVar6 + 0x24));
      *(ulong *)(puVar6 + 0x9c) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x9c) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x3c) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0x9c) - (int)*(undefined8 *)(puVar6 + 0x3c));
      *(ulong *)(puVar6 + 0x94) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0x94) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x34) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0x94) - (int)*(undefined8 *)(puVar6 + 0x34));
      *(ulong *)(puVar6 + 0xac) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0xac) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x4c) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0xac) - (int)*(undefined8 *)(puVar6 + 0x4c));
      *(ulong *)(puVar6 + 0xa4) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0xa4) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x44) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0xa4) - (int)*(undefined8 *)(puVar6 + 0x44));
      *(ulong *)(puVar6 + 0xbc) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0xbc) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x5c) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0xbc) - (int)*(undefined8 *)(puVar6 + 0x5c));
      *(ulong *)(puVar6 + 0xb4) =
           CONCAT44((int)((ulong)*(undefined8 *)(puVar6 + 0xb4) >> 0x20) -
                    (int)((ulong)*(undefined8 *)(puVar6 + 0x54) >> 0x20),
                    (int)*(undefined8 *)(puVar6 + 0xb4) - (int)*(undefined8 *)(puVar6 + 0x54));
      *(int *)(puVar6 + 0xdc) = *(int *)(puVar6 + 0xdc) - *(int *)(puVar6 + 0x7c);
      *(undefined4 *)puVar5 = 1;
    }
    uVar4 = 0;
    if (param_1 != 0) {
      uVar4 = *(uint *)(puVar6 + (long)iVar7 * 4) / param_1;
    }
    iVar7 = *(uint *)(puVar6 + (long)iVar7 * 4) - uVar4 * param_1;
  }
  return iVar7;
}


static lift_fn_register lift_reg_Random(0x4009acUL, (void *)static_cast<int (*)(uint)>(&Random));
