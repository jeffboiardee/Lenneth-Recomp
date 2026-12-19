#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitRandom @ 0x4fff9c

/* InitRandom(unsigned int) */

extern "C" void InitRandom(uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  undefined *puVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_gdwRBuf_00bc5678, 0, 8);
  iVar6 = 1;
  *(uint *)((*(unsigned char **)&PTR_gdwRBuf_00bc5678) + 0xdc) = param_1;
  uVar5 = 1;
  do {
    uVar1 = iVar6 * 0x15;
    uVar2 = param_1 - uVar5;
    iVar6 = iVar6 + 1;
    *(uint *)(puVar4 + (ulong)((uVar1 & 0xffff) % 0x37) * 4) = uVar5;
    param_1 = uVar5;
    uVar5 = uVar2;
  } while (iVar6 != 0x37);
  iVar10 = (int)*(undefined8 *)(puVar4 + 0x14) - (int)*(undefined8 *)(puVar4 + 0x90);
  iVar11 = (int)((ulong)*(undefined8 *)(puVar4 + 0x14) >> 0x20) -
           (int)((ulong)*(undefined8 *)(puVar4 + 0x90) >> 0x20);
  iVar12 = (int)*(undefined8 *)(puVar4 + 0x1c) - (int)*(undefined8 *)(puVar4 + 0x98);
  iVar13 = (int)((ulong)*(undefined8 *)(puVar4 + 0x1c) >> 0x20) -
           (int)((ulong)*(undefined8 *)(puVar4 + 0x98) >> 0x20);
  iVar6 = (int)*(undefined8 *)(puVar4 + 4) - (int)*(undefined8 *)(puVar4 + 0x80);
  iVar7 = (int)((ulong)*(undefined8 *)(puVar4 + 4) >> 0x20) -
          (int)((ulong)*(undefined8 *)(puVar4 + 0x80) >> 0x20);
  iVar8 = (int)*(undefined8 *)(puVar4 + 0xc) - (int)*(undefined8 *)(puVar4 + 0x88);
  iVar9 = (int)((ulong)*(undefined8 *)(puVar4 + 0xc) >> 0x20) -
          (int)((ulong)*(undefined8 *)(puVar4 + 0x88) >> 0x20);
  *(ulong *)(puVar4 + 0xc) = CONCAT44(iVar9,iVar8);
  *(ulong *)(puVar4 + 4) = CONCAT44(iVar7,iVar6);
  iVar6 = (int)*(undefined8 *)(puVar4 + 100) - iVar6;
  iVar7 = (int)((ulong)*(undefined8 *)(puVar4 + 100) >> 0x20) - iVar7;
  iVar8 = (int)*(undefined8 *)(puVar4 + 0x6c) - iVar8;
  iVar9 = (int)((ulong)*(undefined8 *)(puVar4 + 0x6c) >> 0x20) - iVar9;
  *(ulong *)(puVar4 + 0x2c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x2c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xa8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x2c) - (int)*(undefined8 *)(puVar4 + 0xa8));
  *(ulong *)(puVar4 + 0x24) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x24) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xa0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x24) - (int)*(undefined8 *)(puVar4 + 0xa0));
  *(ulong *)(puVar4 + 0x3c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x3c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xb8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x3c) - (int)*(undefined8 *)(puVar4 + 0xb8));
  *(ulong *)(puVar4 + 0x34) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x34) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xb0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x34) - (int)*(undefined8 *)(puVar4 + 0xb0));
  *(ulong *)(puVar4 + 0x1c) = CONCAT44(iVar13,iVar12);
  *(ulong *)(puVar4 + 0x14) = CONCAT44(iVar11,iVar10);
  *(ulong *)(puVar4 + 0x4c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x4c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 200) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x4c) - (int)*(undefined8 *)(puVar4 + 200));
  *(ulong *)(puVar4 + 0x44) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x44) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xc0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x44) - (int)*(undefined8 *)(puVar4 + 0xc0));
  *(ulong *)(puVar4 + 0x5c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x5c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xd8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x5c) - (int)*(undefined8 *)(puVar4 + 0xd8));
  *(ulong *)(puVar4 + 0x54) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x54) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xd0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x54) - (int)*(undefined8 *)(puVar4 + 0xd0));
  *(ulong *)(puVar4 + 0x6c) = CONCAT44(iVar9,iVar8);
  *(ulong *)(puVar4 + 100) = CONCAT44(iVar7,iVar6);
  *(ulong *)(puVar4 + 0x7c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x7c) >> 0x20) - iVar13,
                (int)*(undefined8 *)(puVar4 + 0x7c) - iVar12);
  *(ulong *)(puVar4 + 0x74) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x74) >> 0x20) - iVar11,
                (int)*(undefined8 *)(puVar4 + 0x74) - iVar10);
  *(ulong *)(puVar4 + 0xcc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xcc) >> 0x20) - iVar9,
                (int)*(undefined8 *)(puVar4 + 0xcc) - iVar8);
  *(ulong *)(puVar4 + 0xc4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xc4) >> 0x20) - iVar7,
                (int)*(undefined8 *)(puVar4 + 0xc4) - iVar6);
  *(ulong *)(puVar4 + 0x8c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x8c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x2c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x8c) - (int)*(undefined8 *)(puVar4 + 0x2c));
  *(ulong *)(puVar4 + 0x84) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x84) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x24) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x84) - (int)*(undefined8 *)(puVar4 + 0x24));
  *(ulong *)(puVar4 + 0x9c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x9c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x3c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x9c) - (int)*(undefined8 *)(puVar4 + 0x3c));
  *(ulong *)(puVar4 + 0x94) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x94) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x34) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x94) - (int)*(undefined8 *)(puVar4 + 0x34));
  *(ulong *)(puVar4 + 0xac) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xac) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x4c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xac) - (int)*(undefined8 *)(puVar4 + 0x4c));
  *(ulong *)(puVar4 + 0xa4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xa4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x44) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xa4) - (int)*(undefined8 *)(puVar4 + 0x44));
  *(ulong *)(puVar4 + 0xbc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xbc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x5c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xbc) - (int)*(undefined8 *)(puVar4 + 0x5c));
  *(ulong *)(puVar4 + 0xb4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xb4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x54) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xb4) - (int)*(undefined8 *)(puVar4 + 0x54));
  *(int *)(puVar4 + 0xd4) = *(int *)(puVar4 + 0xd4) - *(int *)(puVar4 + 0x74);
  *(int *)(puVar4 + 0xd8) = *(int *)(puVar4 + 0xd8) - *(int *)(puVar4 + 0x78);
  *(int *)(puVar4 + 0xdc) = *(int *)(puVar4 + 0xdc) - *(int *)(puVar4 + 0x7c);
  *(ulong *)(puVar4 + 0x2c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x2c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xa8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x2c) - (int)*(undefined8 *)(puVar4 + 0xa8));
  *(ulong *)(puVar4 + 0x24) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x24) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xa0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x24) - (int)*(undefined8 *)(puVar4 + 0xa0));
  *(ulong *)(puVar4 + 0xc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x88) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xc) - (int)*(undefined8 *)(puVar4 + 0x88));
  *(ulong *)(puVar4 + 4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x80) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 4) - (int)*(undefined8 *)(puVar4 + 0x80));
  *(ulong *)(puVar4 + 0x4c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x4c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 200) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x4c) - (int)*(undefined8 *)(puVar4 + 200));
  *(ulong *)(puVar4 + 0x44) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x44) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xc0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x44) - (int)*(undefined8 *)(puVar4 + 0xc0));
  *(ulong *)(puVar4 + 0x1c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x1c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x98) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x1c) - (int)*(undefined8 *)(puVar4 + 0x98));
  *(ulong *)(puVar4 + 0x14) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x14) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x90) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x14) - (int)*(undefined8 *)(puVar4 + 0x90));
  *(ulong *)(puVar4 + 0x3c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x3c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xb8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x3c) - (int)*(undefined8 *)(puVar4 + 0xb8));
  *(ulong *)(puVar4 + 0x34) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x34) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xb0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x34) - (int)*(undefined8 *)(puVar4 + 0xb0));
  *(ulong *)(puVar4 + 0x5c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x5c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xd8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x5c) - (int)*(undefined8 *)(puVar4 + 0xd8));
  *(ulong *)(puVar4 + 0x54) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x54) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xd0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x54) - (int)*(undefined8 *)(puVar4 + 0xd0));
  *(ulong *)(puVar4 + 0x8c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x8c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x2c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x8c) - (int)*(undefined8 *)(puVar4 + 0x2c));
  *(ulong *)(puVar4 + 0x84) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x84) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x24) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x84) - (int)*(undefined8 *)(puVar4 + 0x24));
  *(ulong *)(puVar4 + 0x7c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x7c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x1c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x7c) - (int)*(undefined8 *)(puVar4 + 0x1c));
  *(ulong *)(puVar4 + 0x74) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x74) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x14) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x74) - (int)*(undefined8 *)(puVar4 + 0x14));
  *(ulong *)(puVar4 + 0x9c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x9c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x3c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x9c) - (int)*(undefined8 *)(puVar4 + 0x3c));
  *(ulong *)(puVar4 + 0x94) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x94) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x34) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x94) - (int)*(undefined8 *)(puVar4 + 0x34));
  *(ulong *)(puVar4 + 0xac) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xac) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x4c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xac) - (int)*(undefined8 *)(puVar4 + 0x4c));
  *(ulong *)(puVar4 + 0xa4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xa4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x44) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xa4) - (int)*(undefined8 *)(puVar4 + 0x44));
  *(ulong *)(puVar4 + 0xbc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xbc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x5c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xbc) - (int)*(undefined8 *)(puVar4 + 0x5c));
  *(ulong *)(puVar4 + 0xb4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xb4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x54) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xb4) - (int)*(undefined8 *)(puVar4 + 0x54));
  *(ulong *)(puVar4 + 0x6c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x6c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xc) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x6c) - (int)*(undefined8 *)(puVar4 + 0xc));
  *(ulong *)(puVar4 + 100) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 100) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 4) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 100) - (int)*(undefined8 *)(puVar4 + 4));
  iVar6 = *(int *)(puVar4 + 0xd4);
  iVar8 = *(int *)(puVar4 + 0xd8);
  iVar9 = *(int *)(puVar4 + 0xdc);
  iVar7 = *(int *)(puVar4 + 0x74);
  iVar10 = *(int *)(puVar4 + 0x7c);
  *(ulong *)(puVar4 + 0xc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x88) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xc) - (int)*(undefined8 *)(puVar4 + 0x88));
  *(ulong *)(puVar4 + 4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x80) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 4) - (int)*(undefined8 *)(puVar4 + 0x80));
  *(ulong *)(puVar4 + 0xcc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xcc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x6c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xcc) - (int)*(undefined8 *)(puVar4 + 0x6c));
  *(ulong *)(puVar4 + 0xc4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xc4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 100) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xc4) - (int)*(undefined8 *)(puVar4 + 100));
  *(int *)(puVar4 + 0xd4) = iVar6 - iVar7;
  *(int *)(puVar4 + 0xd8) = iVar8 - *(int *)(puVar4 + 0x78);
  *(int *)(puVar4 + 0xdc) = iVar9 - iVar10;
  *(ulong *)(puVar4 + 0x1c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x1c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x98) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x1c) - (int)*(undefined8 *)(puVar4 + 0x98));
  *(ulong *)(puVar4 + 0x14) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x14) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x90) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x14) - (int)*(undefined8 *)(puVar4 + 0x90));
  *(ulong *)(puVar4 + 0x2c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x2c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xa8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x2c) - (int)*(undefined8 *)(puVar4 + 0xa8));
  *(ulong *)(puVar4 + 0x24) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x24) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xa0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x24) - (int)*(undefined8 *)(puVar4 + 0xa0));
  *(ulong *)(puVar4 + 0x3c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x3c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xb8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x3c) - (int)*(undefined8 *)(puVar4 + 0xb8));
  *(ulong *)(puVar4 + 0x34) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x34) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xb0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x34) - (int)*(undefined8 *)(puVar4 + 0xb0));
  *(ulong *)(puVar4 + 0x7c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x7c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x1c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x7c) - (int)*(undefined8 *)(puVar4 + 0x1c));
  *(ulong *)(puVar4 + 0x74) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x74) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x14) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x74) - (int)*(undefined8 *)(puVar4 + 0x14));
  *(ulong *)(puVar4 + 0x4c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x4c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 200) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x4c) - (int)*(undefined8 *)(puVar4 + 200));
  *(ulong *)(puVar4 + 0x44) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x44) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xc0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x44) - (int)*(undefined8 *)(puVar4 + 0xc0));
  *(ulong *)(puVar4 + 0x5c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x5c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xd8) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x5c) - (int)*(undefined8 *)(puVar4 + 0xd8));
  *(ulong *)(puVar4 + 0x54) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x54) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xd0) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x54) - (int)*(undefined8 *)(puVar4 + 0xd0));
  *(ulong *)(puVar4 + 0x6c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x6c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0xc) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x6c) - (int)*(undefined8 *)(puVar4 + 0xc));
  *(ulong *)(puVar4 + 100) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 100) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 4) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 100) - (int)*(undefined8 *)(puVar4 + 4));
  *(ulong *)(puVar4 + 0x8c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x8c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x2c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x8c) - (int)*(undefined8 *)(puVar4 + 0x2c));
  *(ulong *)(puVar4 + 0x84) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x84) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x24) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x84) - (int)*(undefined8 *)(puVar4 + 0x24));
  *(ulong *)(puVar4 + 0x9c) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x9c) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x3c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x9c) - (int)*(undefined8 *)(puVar4 + 0x3c));
  *(ulong *)(puVar4 + 0x94) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0x94) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x34) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0x94) - (int)*(undefined8 *)(puVar4 + 0x34));
  *(int *)(puVar4 + 0xd4) = (iVar6 - iVar7) - *(int *)(puVar4 + 0x74);
  *(int *)(puVar4 + 0xd8) = (iVar8 - *(int *)(puVar4 + 0x78)) - *(int *)(puVar4 + 0x78);
  puVar3 = (decltype(puVar3))lift_load(&PTR_gnRandPos_00bc2e68, 0, 8);
  *(int *)(puVar4 + 0xdc) = (iVar9 - iVar10) - *(int *)(puVar4 + 0x7c);
  *(ulong *)(puVar4 + 0xac) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xac) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x4c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xac) - (int)*(undefined8 *)(puVar4 + 0x4c));
  *(ulong *)(puVar4 + 0xa4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xa4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x44) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xa4) - (int)*(undefined8 *)(puVar4 + 0x44));
  *(ulong *)(puVar4 + 0xbc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xbc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x5c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xbc) - (int)*(undefined8 *)(puVar4 + 0x5c));
  *(ulong *)(puVar4 + 0xb4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xb4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x54) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xb4) - (int)*(undefined8 *)(puVar4 + 0x54));
  *(ulong *)(puVar4 + 0xcc) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xcc) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 0x6c) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xcc) - (int)*(undefined8 *)(puVar4 + 0x6c));
  *(ulong *)(puVar4 + 0xc4) =
       CONCAT44((int)((ulong)*(undefined8 *)(puVar4 + 0xc4) >> 0x20) -
                (int)((ulong)*(undefined8 *)(puVar4 + 100) >> 0x20),
                (int)*(undefined8 *)(puVar4 + 0xc4) - (int)*(undefined8 *)(puVar4 + 100));
  *(undefined4 *)puVar3 = 0x37;
  return;
}


static lift_fn_register lift_reg_InitRandom(0x3fff9cUL, (void *)static_cast<void (*)(uint)>(&InitRandom));
