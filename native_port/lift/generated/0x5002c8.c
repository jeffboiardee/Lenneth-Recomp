#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Random @ 0x5002c8

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Random() */

undefined4 Random(void)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
  iVar7 = *(int *)lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
  iVar6 = iVar7 + 1;
  *(int *)lift_load(&PTR_gnRandPos_00bc2e68, 0, 8) = iVar6;
  puVar5 = (decltype(puVar5))lift_load(&PTR_gdwRBuf_00bc5678, 0, 8);
  if (0x36 < iVar7) {
    puVar3 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa0);
    uVar19 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xb8);
    uVar18 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xb0);
    puVar1 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x24);
    iVar6 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 4) -
            (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x80);
    iVar7 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 4) >> 0x20) -
            (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x80) >> 0x20);
    iVar8 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc) -
            (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x88);
    iVar9 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc) >> 0x20) -
            (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x88) >> 0x20);
    uVar21 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 200);
    uVar20 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xc0);
    uVar11 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xd8);
    uVar10 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xd0);
    iVar12 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x14) -
             (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x90);
    iVar13 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x14) >> 0x20) -
             (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x90) >> 0x20);
    iVar14 = (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x1c) -
             (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x98);
    iVar15 = (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x1c) >> 0x20) -
             (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x98) >> 0x20);
    uVar17 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x5c);
    uVar16 = *(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x54);
    puVar2 = (undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x24);
    *(ulong *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) =
         CONCAT44((int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) >> 0x20) -
                  (int)((ulong)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa8) >> 0x20),
                  (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0x2c) -
                  (int)*(undefined8 *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xa8));
    *puVar2 = CONCAT44((int)((ulong)*puVar1 >> 0x20) - (int)((ulong)*puVar3 >> 0x20),
                       (int)*puVar1 - (int)*puVar3);
    *(ulong *)(puVar5 + 0x1c) = CONCAT44(iVar15,iVar14);
    *(ulong *)(puVar5 + 0x14) = CONCAT44(iVar13,iVar12);
    *(ulong *)(puVar5 + 0x3c) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x3c) >> 0x20) -
                  (int)((ulong)uVar19 >> 0x20),(int)*(undefined8 *)(puVar5 + 0x3c) - (int)uVar19);
    *(ulong *)(puVar5 + 0x34) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x34) >> 0x20) -
                  (int)((ulong)uVar18 >> 0x20),(int)*(undefined8 *)(puVar5 + 0x34) - (int)uVar18);
    *(ulong *)(puVar5 + 0xc) = CONCAT44(iVar9,iVar8);
    *(ulong *)(puVar5 + 4) = CONCAT44(iVar7,iVar6);
    iVar6 = (int)*(undefined8 *)(puVar5 + 100) - iVar6;
    iVar7 = (int)((ulong)*(undefined8 *)(puVar5 + 100) >> 0x20) - iVar7;
    iVar8 = (int)*(undefined8 *)(puVar5 + 0x6c) - iVar8;
    iVar9 = (int)((ulong)*(undefined8 *)(puVar5 + 0x6c) >> 0x20) - iVar9;
    *(ulong *)(puVar5 + 0x6c) = CONCAT44(iVar9,iVar8);
    *(ulong *)(puVar5 + 100) = CONCAT44(iVar7,iVar6);
    *(ulong *)(puVar5 + 0x4c) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x4c) >> 0x20) -
                  (int)((ulong)uVar21 >> 0x20),(int)*(undefined8 *)(puVar5 + 0x4c) - (int)uVar21);
    *(ulong *)(puVar5 + 0x44) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x44) >> 0x20) -
                  (int)((ulong)uVar20 >> 0x20),(int)*(undefined8 *)(puVar5 + 0x44) - (int)uVar20);
    *(ulong *)(puVar5 + 0x5c) =
         CONCAT44((int)((ulong)uVar17 >> 0x20) - (int)((ulong)uVar11 >> 0x20),
                  (int)uVar17 - (int)uVar11);
    *(ulong *)(puVar5 + 0x54) =
         CONCAT44((int)((ulong)uVar16 >> 0x20) - (int)((ulong)uVar10 >> 0x20),
                  (int)uVar16 - (int)uVar10);
    *(ulong *)(puVar5 + 0x7c) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x7c) >> 0x20) - iVar15,
                  (int)*(undefined8 *)(puVar5 + 0x7c) - iVar14);
    *(ulong *)(puVar5 + 0x74) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x74) >> 0x20) - iVar13,
                  (int)*(undefined8 *)(puVar5 + 0x74) - iVar12);
    *(ulong *)(puVar5 + 0xcc) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0xcc) >> 0x20) - iVar9,
                  (int)*(undefined8 *)(puVar5 + 0xcc) - iVar8);
    *(ulong *)(puVar5 + 0xc4) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0xc4) >> 0x20) - iVar7,
                  (int)*(undefined8 *)(puVar5 + 0xc4) - iVar6);
    *(int *)(puVar5 + 0xd4) = *(int *)(puVar5 + 0xd4) - *(int *)(puVar5 + 0x74);
    *(int *)(puVar5 + 0xd8) = *(int *)(puVar5 + 0xd8) - *(int *)(puVar5 + 0x78);
    iVar6 = 1;
    *(ulong *)(puVar5 + 0x8c) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x8c) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x2c) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0x8c) - (int)*(undefined8 *)(puVar5 + 0x2c));
    *(ulong *)(puVar5 + 0x84) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x84) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x24) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0x84) - (int)*(undefined8 *)(puVar5 + 0x24));
    *(ulong *)(puVar5 + 0x9c) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x9c) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x3c) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0x9c) - (int)*(undefined8 *)(puVar5 + 0x3c));
    *(ulong *)(puVar5 + 0x94) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0x94) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x34) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0x94) - (int)*(undefined8 *)(puVar5 + 0x34));
    *(ulong *)(puVar5 + 0xac) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0xac) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x4c) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0xac) - (int)*(undefined8 *)(puVar5 + 0x4c));
    *(ulong *)(puVar5 + 0xa4) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0xa4) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x44) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0xa4) - (int)*(undefined8 *)(puVar5 + 0x44));
    *(ulong *)(puVar5 + 0xbc) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0xbc) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x5c) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0xbc) - (int)*(undefined8 *)(puVar5 + 0x5c));
    *(ulong *)(puVar5 + 0xb4) =
         CONCAT44((int)((ulong)*(undefined8 *)(puVar5 + 0xb4) >> 0x20) -
                  (int)((ulong)*(undefined8 *)(puVar5 + 0x54) >> 0x20),
                  (int)*(undefined8 *)(puVar5 + 0xb4) - (int)*(undefined8 *)(puVar5 + 0x54));
    *(int *)(puVar5 + 0xdc) = *(int *)(puVar5 + 0xdc) - *(int *)(puVar5 + 0x7c);
    *(undefined4 *)puVar4 = 1;
  }
  return *(undefined4 *)(puVar5 + (long)iVar6 * 4);
}


static lift_fn_register lift_reg_Random(0x4002c8UL, (void *)static_cast<undefined4 (*)()>(&Random));
