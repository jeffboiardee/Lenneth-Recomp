#include <type_traits>
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MainWindowOut @ 0x503b1c

/* WARNING: Type propagation algorithm not settling */
/* MainWindowOut(windowdata_tag*, int, int) */

void MainWindowOut(windowdata_tag *param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  unsigned char wVar3;
  unsigned char wVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  short sVar8;
  ushort uVar9;
  short sVar10;
  short sVar11;
  long lVar12;
  short sVar13;
  undefined8 uVar14;
  undefined *puVar15;
  undefined *puVar16;
  ulong *puVar17;
  uint uVar18;
  undefined4 uVar19;
  uint uVar20;
  uint uVar21;
  long lVar22;
  int iVar23;
  undefined4 uVar24;
  uint uVar25;
  int iVar26;
  ulong *puVar27;
  long lVar28;
  uint uVar29;
  ulong uVar30;
  long lVar31;
  uint uVar32;
  ulong uVar33;
  ulong uVar34;
  undefined *puVar35;
  DR_TWIN *pDVar36;
  undefined *puVar37;
  undefined8 uVar38;
  ulong uVar39;
  ulong uVar40;
  int local_bc;
  alignas(16) unsigned char lift_frame_a0[0x14];
  /* NOTE: hand-fixed: _uStack_98 is Ghidra's 8-byte view of the record at +8 (x, y shorts at +0xc/+0xe). */
  unsigned long long &_uStack_98 = *(unsigned long long *)(lift_frame_a0 + 0x8);
  undefined8 &local_a0 = *(undefined8 *)(lift_frame_a0 + 0x0);
  undefined4 &uStack_98 = *(undefined4 *)(lift_frame_a0 + 0x8);
  short &sStack_94 = *(short *)(lift_frame_a0 + 0xc);
  short &sStack_92 = *(short *)(lift_frame_a0 + 0xe);
  undefined4 &local_90 = *(undefined4 *)(lift_frame_a0 + 0x10);
  alignas(16) unsigned char lift_frame_80[0x10];
  undefined8 &local_80 = *(undefined8 *)(lift_frame_80 + 0x0);
  long &local_78 = *(long *)(lift_frame_80 + 0x8);
  
  puVar15 = (decltype(puVar15))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
  uVar14 = (decltype(uVar14))lift_load(&DAT_00a02368, 0, 8);
  lVar12 = tpidr_el0;
  local_78 = *(long *)(lVar12 + 0x28);
  if ((param_1 != (windowdata_tag *)0x0) && (wVar3 = (*(unsigned char *)param_1), wVar3 != (unsigned char)0xff)) {
    puVar37 = (decltype(puVar37))lift_load(&PTR_WindowSysData_00bc3d28, 0, 8);
    do {
      puVar35 = (decltype(puVar35))lift_load(&PTR_AsciiWork_00bc2ef0, 0, 8);
      wVar4 = ((unsigned char *)param_1)[1];
      uVar29 = *(short *)(puVar37 + (ulong)(byte)wVar4 * 4) + param_2 +
               (int)*(short *)(((unsigned char *)param_1) + 0xc);
      if ((((int)uVar29 < 0x200) &&
          (iVar1 = *(short *)((long)(puVar37 + (ulong)(byte)wVar4 * 4) + 2) + param_3 +
                   (int)*(short *)(((unsigned char *)param_1) + 0xe), iVar1 < 0xf0)) && ((byte)wVar3 < 9)) {
        uVar33 = (ulong)(byte)wVar4 << 3 | 1;
        uVar20 = uVar29 & 0xffff | iVar1 * 0x10000;
        sVar8 = (short)param_2;
        sVar10 = (short)param_3;
        sVar13 = (short)uVar29;
        switch(wVar3) {
        case (unsigned char)0x0:
          if ((-1 < (int)(uVar29 + (int)*(short *)(((unsigned char *)param_1) + 0x10))) &&
             (-1 < iVar1 + *(short *)(((unsigned char *)param_1) + 0x12))) {
            puVar17 = (ulong *)xpGetSPADAddress();
            *(undefined4 *)(puVar17 + 1) = 0x64808080;
            *puVar17 = *puVar17 | 3;
            *(undefined2 *)((long)puVar17 + 0x12) = 0x7fc7;
            *(undefined4 *)((long)puVar17 + 0x14) = 0x60010;
            uVar18 = *(uint *)(((unsigned char *)param_1) + 4);
            if ((uVar18 & 6) == 0) {
              *(undefined2 *)(puVar17 + 2) = 0xe56c;
              *(uint *)((long)puVar17 + 0xc) = uVar20;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar30 = puVar17[1];
              uVar34 = *puVar17;
              lVar22 = uVar33 * 8;
              puVar27[2] = puVar17[2];
              puVar27[1] = uVar30;
              *puVar27 = uVar34;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              puVar37 = (decltype(puVar37))lift_load(&PTR_obi_00bc06b8, 0, 8);
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar22 + (long)*(int *)lift_load(&PTR_obi_00bc06b8, 0, 8) * 0xa00
                             ) & 0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar23 = *(int *)puVar37;
              uVar34 = *(ulong *)puVar15;
              uVar30 = *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00);
              *(ulong *)puVar15 = uVar34 + 0x18;
              *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00) =
                   uVar34 & 0xfffffffffffffffc | uVar30 & 3;
              uVar18 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            puVar37 = (decltype(puVar37))lift_load(&PTR_obi_00bc06b8, 0, 8);
            if ((uVar18 & 5) == 0) {
              *(undefined2 *)(puVar17 + 2) = 0xeb6c;
              *(uint *)((long)puVar17 + 0xc) =
                   (uVar29 & 0xffff | (iVar1 + (uint)*(ushort *)(((unsigned char *)param_1) + 0x12)) * 0x10000) -
                   0x60000;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar30 = puVar17[1];
              uVar34 = *puVar17;
              puVar27[2] = puVar17[2];
              puVar27[1] = uVar30;
              *puVar27 = uVar34;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              lVar22 = uVar33 * 8;
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar22 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar23 = *(int *)puVar37;
              uVar34 = *(ulong *)puVar15;
              uVar30 = *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00);
              *(ulong *)puVar15 = uVar34 + 0x18;
              *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00) =
                   uVar34 & 0xfffffffffffffffc | uVar30 & 3;
              uVar18 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar18 & 10) == 0) {
              *(undefined2 *)(puVar17 + 2) = 0xe57c;
              lVar22 = uVar33 * 8;
              *(uint *)((long)puVar17 + 0xc) =
                   (uVar29 + *(ushort *)(((unsigned char *)param_1) + 0x10)) - 0xc & 0xffff | iVar1 * 0x10000;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar30 = puVar17[1];
              uVar34 = *puVar17;
              puVar27[2] = puVar17[2];
              puVar27[1] = uVar30;
              *puVar27 = uVar34;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar22 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar23 = *(int *)puVar37;
              uVar34 = *(ulong *)puVar15;
              uVar30 = *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00);
              *(ulong *)puVar15 = uVar34 + 0x18;
              *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00) =
                   uVar34 & 0xfffffffffffffffc | uVar30 & 3;
              uVar18 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar18 & 9) == 0) {
              *(undefined2 *)(puVar17 + 2) = 0xeb7c;
              *(uint *)((long)puVar17 + 0xc) =
                   ((uVar29 + *(ushort *)(((unsigned char *)param_1) + 0x10)) - 0xc & 0xffff |
                   (iVar1 + (uint)*(ushort *)(((unsigned char *)param_1) + 0x12)) * 0x10000) - 0x60000;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar30 = puVar17[1];
              uVar34 = *puVar17;
              puVar27[2] = puVar17[2];
              puVar27[1] = uVar30;
              *puVar27 = uVar34;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              lVar22 = uVar33 * 8;
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar22 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar23 = *(int *)puVar37;
              uVar34 = *(ulong *)puVar15;
              uVar30 = *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00);
              puVar17 = (ulong *)(uVar34 + 0x18);
              *(ulong **)puVar15 = puVar17;
              *(ulong *)(puVar35 + lVar22 + (long)iVar23 * 0xa00) =
                   uVar34 & 0xfffffffffffffffc | uVar30 & 3;
            }
            else {
              puVar17 = (ulong *)(*(ulong **)puVar15);
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
            }
            lVar28 = uVar33 * 8;
            *puVar17 = *puVar17 & 0xfffffffffffffffc | 1;
            *(uint *)(puVar17 + 1) =
                 *(uint *)lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8) >> 4 & 0x10 |
                 *(uint *)lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8) >> 6 & 0xf | 0xe1000200;
            *puVar17 = *(ulong *)(puVar35 + lVar28 + (long)*(int *)puVar37 * 0xa00) &
                       0xfffffffffffffffc | 1;
            lVar22 = *(long *)puVar15;
            *(ulong *)(puVar35 + lVar28 + (long)*(int *)puVar37 * 0xa00) =
                 (ulong)puVar17 & 0xfffffffffffffffc |
                 *(ulong *)(puVar35 + lVar28 + (long)*(int *)puVar37 * 0xa00) & 3;
            *(long *)puVar15 = lVar22 + 0x10;
            puVar17 = (ulong *)xpGetSPADAddress();
            iVar23 = iVar1 * 0x10000;
            *puVar17 = *puVar17 | 3;
            *(undefined1 *)((long)puVar17 + 0xb) = 0x38;
            uVar20 = *(uint *)(((unsigned char *)param_1) + 4);
            if ((uVar20 >> 1 & 1) == 0) {
              if ((uVar20 & 0xc) == 8) {
                uVar19 = 0x38afebff;
                lVar22 = 0x10;
                lVar31 = 0x18;
                *(undefined4 *)(puVar17 + 1) = 0x38afebff;
                uVar24 = 0x38afebff;
              }
              else if ((uVar20 & 0xc) == 4) {
                uVar19 = 0x3860d8ff;
                lVar22 = 0x10;
                lVar31 = 0x18;
                *(undefined4 *)(puVar17 + 1) = 0x3860d8ff;
                uVar24 = 0x3860d8ff;
              }
              else {
                uVar19 = 0x38afebff;
                uVar24 = 0x60d8ff;
                lVar22 = 0x18;
                lVar31 = 0x10;
                *(undefined4 *)(puVar17 + 1) = 0x38afebff;
              }
              *(undefined4 *)((long)puVar17 + lVar22) = uVar19;
              *(undefined4 *)((long)puVar17 + lVar31) = uVar24;
              *(undefined4 *)(puVar17 + 4) = uVar24;
              *(uint *)((long)puVar17 + 0xc) = uVar29 + 0xc & 0xffff | iVar1 * 0x10000;
              uVar20 = (uVar29 + *(ushort *)(((unsigned char *)param_1) + 0x10)) - 0xc;
              *(uint *)((long)puVar17 + 0x1c) = iVar23 + 0x20000U | uVar29 + 0xc & 0xffff;
              *(uint *)((long)puVar17 + 0x24) = iVar23 + 0x20000U | uVar20 & 0xffff;
              *(uint *)((long)puVar17 + 0x14) = uVar20 & 0xffff | iVar1 * 0x10000;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar34 = puVar17[1];
              uVar33 = *puVar17;
              uVar39 = puVar17[3];
              uVar30 = puVar17[2];
              puVar27[4] = puVar17[4];
              puVar27[1] = uVar34;
              *puVar27 = uVar33;
              puVar27[3] = uVar39;
              puVar27[2] = uVar30;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar28 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar26 = *(int *)puVar37;
              uVar33 = *(ulong *)puVar15;
              uVar34 = *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00);
              *(ulong *)puVar15 = uVar33 + 0x28;
              *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00) =
                   uVar33 & 0xfffffffffffffffc | uVar34 & 3;
              uVar20 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar20 & 1) == 0) {
              if ((uVar20 & 0xc) == 8) {
                uVar18 = (uint)*(byte *)((long)puVar17 + 0xb) << 0x18 | 0x4898c0;
LAB_0050464c:
                lVar22 = 0x10;
                lVar31 = 0x18;
                uVar25 = uVar18;
              }
              else {
                uVar25 = 0x105878;
                uVar18 = (uint)*(byte *)((long)puVar17 + 0xb) << 0x18;
                if ((uVar20 & 0xc) == 4) {
                  uVar18 = uVar18 | 0x105878;
                  goto LAB_0050464c;
                }
                uVar18 = uVar18 | 0x4898c0;
                lVar22 = 0x18;
                lVar31 = 0x10;
              }
              *(uint *)(puVar17 + 1) = uVar18;
              *(uint *)((long)puVar17 + lVar22) = uVar18;
              *(uint *)((long)puVar17 + lVar31) = uVar25;
              *(uint *)(puVar17 + 4) = uVar25;
              iVar26 = (iVar1 + (uint)*(ushort *)(((unsigned char *)param_1) + 0x12)) * 0x10000;
              *(uint *)((long)puVar17 + 0xc) = iVar26 - 0x20000U | uVar29 + 0xc & 0xffff;
              uVar20 = (uVar29 + *(ushort *)(((unsigned char *)param_1) + 0x10)) - 0xc;
              *(uint *)((long)puVar17 + 0x14) = iVar26 - 0x20000U | uVar20 & 0xffff;
              uVar9 = *(ushort *)(((unsigned char *)param_1) + 0x12);
              *(uint *)((long)puVar17 + 0x1c) =
                   uVar29 + 0xc & 0xffff | ((uint)uVar9 + iVar1) * 0x10000;
              *(uint *)((long)puVar17 + 0x24) = uVar20 & 0xffff | ((uint)uVar9 + iVar1) * 0x10000;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar34 = puVar17[1];
              uVar33 = *puVar17;
              uVar39 = puVar17[3];
              uVar30 = puVar17[2];
              puVar27[4] = puVar17[4];
              puVar27[1] = uVar34;
              *puVar27 = uVar33;
              puVar27[3] = uVar39;
              puVar27[2] = uVar30;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar28 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar26 = *(int *)puVar37;
              uVar33 = *(ulong *)puVar15;
              uVar34 = *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00);
              *(ulong *)puVar15 = uVar33 + 0x28;
              *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00) =
                   uVar33 & 0xfffffffffffffffc | uVar34 & 3;
              uVar20 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar20 >> 2 & 1) == 0) {
              if ((uVar20 & 3) == 1) {
                uVar18 = (uint)*(byte *)((long)puVar17 + 0xb) << 0x18 | 0xafebff;
                uVar25 = uVar18;
              }
              else {
                uVar25 = 0x60d8ff;
                uVar18 = (uint)*(byte *)((long)puVar17 + 0xb) << 0x18;
                if ((uVar20 & 3) == 2) {
                  uVar18 = uVar18 | 0x60d8ff;
                  uVar25 = uVar18;
                }
                else {
                  uVar18 = uVar18 | 0xafebff;
                }
              }
              *(uint *)(puVar17 + 3) = uVar25;
              *(uint *)(puVar17 + 4) = uVar25;
              *(uint *)(puVar17 + 2) = uVar18;
              *(uint *)((long)puVar17 + 0x14) = iVar23 + 0x40000U | uVar29 + 4 & 0xffff;
              *(uint *)(puVar17 + 1) = uVar18;
              *(uint *)((long)puVar17 + 0xc) = iVar23 + 0x40000U | uVar29 & 0xffff;
              iVar26 = (iVar1 + (uint)*(ushort *)(((unsigned char *)param_1) + 0x12)) * 0x10000;
              *(uint *)((long)puVar17 + 0x24) = iVar26 - 0x40000U | uVar29 + 4 & 0xffff;
              *(uint *)((long)puVar17 + 0x1c) = iVar26 - 0x40000U | uVar29 & 0xffff;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar34 = puVar17[1];
              uVar33 = *puVar17;
              uVar39 = puVar17[3];
              uVar30 = puVar17[2];
              puVar27[4] = puVar17[4];
              puVar27[1] = uVar34;
              *puVar27 = uVar33;
              puVar27[3] = uVar39;
              puVar27[2] = uVar30;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar28 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar26 = *(int *)puVar37;
              uVar33 = *(ulong *)puVar15;
              uVar34 = *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00);
              *(ulong *)puVar15 = uVar33 + 0x28;
              *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00) =
                   uVar33 & 0xfffffffffffffffc | uVar34 & 3;
              uVar20 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar20 >> 3 & 1) == 0) {
              if ((uVar20 & 3) == 1) {
                uVar18 = (uint)*(byte *)((long)puVar17 + 0xb) << 0x18 | 0x4898c0;
                uVar25 = uVar18;
              }
              else {
                uVar25 = 0x105878;
                uVar18 = (uint)*(byte *)((long)puVar17 + 0xb) << 0x18;
                if ((uVar20 & 3) == 2) {
                  uVar18 = uVar18 | 0x105878;
                  uVar25 = uVar18;
                }
                else {
                  uVar18 = uVar18 | 0x4898c0;
                }
              }
              *(uint *)(puVar17 + 1) = uVar18;
              *(uint *)(puVar17 + 2) = uVar18;
              *(uint *)(puVar17 + 3) = uVar25;
              *(uint *)(puVar17 + 4) = uVar25;
              uVar20 = (uVar29 - 4) + (uint)*(ushort *)(((unsigned char *)param_1) + 0x10);
              *(uint *)((long)puVar17 + 0xc) = iVar23 + 0x40000U | uVar20 & 0xffff;
              uVar9 = *(ushort *)(((unsigned char *)param_1) + 0x10);
              *(uint *)((long)puVar17 + 0x14) = iVar23 + 0x40000U | uVar9 + uVar29 & 0xffff;
              iVar26 = (iVar1 + (uint)*(ushort *)(((unsigned char *)param_1) + 0x12)) * 0x10000;
              *(uint *)((long)puVar17 + 0x24) = iVar26 - 0x40000U | uVar9 + uVar29 & 0xffff;
              *(uint *)((long)puVar17 + 0x1c) = iVar26 - 0x40000U | uVar20 & 0xffff;
              puVar27 = (ulong *)(*(ulong **)puVar15);
              uVar34 = puVar17[1];
              uVar33 = *puVar17;
              uVar39 = puVar17[3];
              uVar30 = puVar17[2];
              puVar27[4] = puVar17[4];
              puVar27[1] = uVar34;
              *puVar27 = uVar33;
              puVar27[3] = uVar39;
              puVar27[2] = uVar30;
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
              **(ulong **)puVar15 =
                   *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar28 + (long)*(int *)puVar37 * 0xa00) &
                   0xfffffffffffffffc | **(ulong **)puVar15 & 3;
              iVar26 = *(int *)puVar37;
              uVar33 = *(ulong *)puVar15;
              uVar34 = *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00);
              pDVar36 = (DR_TWIN *)(uVar33 + 0x28);
              *(DR_TWIN **)puVar15 = pDVar36;
              *(ulong *)(puVar35 + lVar28 + (long)iVar26 * 0xa00) =
                   uVar33 & 0xfffffffffffffffc | uVar34 & 3;
            }
            else {
              pDVar36 = (DR_TWIN *)(*(DR_TWIN **)puVar15);
              puVar35 = (decltype(puVar35))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
            }
            local_bc = uVar29 - 4;
            local_80 = 0;
            xpLibgpu_SetTexWindow(pDVar36,(PS1_RECT *)&local_80);
            *(ulong *)pDVar36 =
                 *(ulong *)(puVar35 + lVar28 + (long)*(int *)puVar37 * 0xa00) & 0xfffffffffffffffc |
                 *(ulong *)pDVar36 & 3;
            lVar22 = *(long *)puVar15;
            *(ulong *)(puVar35 + lVar28 + (long)*(int *)puVar37 * 0xa00) =
                 (ulong)pDVar36 & 0xfffffffffffffffc |
                 *(ulong *)(puVar35 + lVar28 + (long)*(int *)puVar37 * 0xa00) & 3;
            *(long *)puVar15 = lVar22 + 0x10;
            iVar26 = (int)(((uint)*(ushort *)(((unsigned char *)param_1) + 0x10) +
                           (uint)(*(ushort *)(((unsigned char *)param_1) + 0x10) >> 0xf)) * 0x10000) >> 0x11;
            if (0xfe < iVar26) {
              iVar26 = 0xff;
            }
            puVar17 = (ulong *)xpGetSPADAddress();
            *(undefined1 *)((long)puVar17 + 0xb) = 0x2c;
            *puVar17 = *puVar17 | 3;
            lVar22 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
            uVar20 = iVar23 + 0x20000;
            *(uint *)(puVar17 + 1) =
                 *(byte *)(lVar22 + 0x170) + 0x40 | (uint)*(byte *)(lVar22 + 0x171) * 0x100 + 0x4000
                 | (uint)*(byte *)(lVar22 + 0x172) * 0x10000 + 0x400000 | 0x2c000000;
            *(uint *)((long)puVar17 + 0xc) = uVar20 | uVar29 + 4 & 0xffff;
            uVar18 = local_bc + (uint)*(ushort *)(((unsigned char *)param_1) + 0x10);
            *(uint *)((long)puVar17 + 0x14) = uVar20 | uVar18 & 0xffff;
            uVar9 = *(ushort *)(((unsigned char *)param_1) + 0x12);
            iVar23 = iVar1 + (uint)uVar9 + -2;
            *(uint *)((long)puVar17 + 0x1c) = uVar29 + 4 & 0xffff | iVar23 * 0x10000;
            *(uint *)((long)puVar17 + 0x24) = uVar18 & 0xffff | iVar23 * 0x10000;
            puVar37 = (decltype(puVar37))lift_load(&PTR_WindowSysData_00bc3d28, 0, 8);
            puVar35 = (decltype(puVar35))lift_load(&PTR_obi_00bc06b8, 0, 8);
            iVar23 = *(short *)(((unsigned char *)param_1) + 0xc) + param_2;
            if (iVar23 < 0) {
              iVar23 = iVar23 + 1;
            }
            uVar25 = (iVar23 >> 1) + 4;
            uVar21 = ((iVar23 >> 1) + iVar26) - 4;
            uVar29 = (uint)(short)(*(short *)(((unsigned char *)param_1) + 0xe) + sVar10 + 2);
            uVar32 = (uint)(short)(*(short *)(((unsigned char *)param_1) + 0xe) + sVar10 + *(short *)(((unsigned char *)param_1) + 0x12) +
                                  -2);
            if ((uVar21 & 0xff) < (uVar25 & 0xff)) {
              uVar21 = uVar21 - uVar25;
              uVar25 = 0;
            }
            if ((int)uVar32 < (int)uVar29) {
              do {
                uVar29 = uVar29 + 0x40 & 0xff;
                uVar32 = uVar32 + 0x40 & 0xff;
              } while (uVar32 < uVar29);
              uVar2 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            else {
              uVar2 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar2 & 1) != 0) {
              sVar8 = (short)(iVar1 + (uint)uVar9) + -4;
              uVar32 = uVar32 - 2;
              *(short *)((long)puVar17 + 0x1e) = sVar8;
              *(short *)((long)puVar17 + 0x26) = sVar8;
              uVar2 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar2 >> 1 & 1) != 0) {
              uVar29 = uVar29 + 2;
              sVar8 = (short)(uVar20 >> 0x10) + 2;
              *(short *)((long)puVar17 + 0xe) = sVar8;
              *(short *)((long)puVar17 + 0x16) = sVar8;
              uVar2 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar2 >> 2 & 1) != 0) {
              uVar25 = uVar25 + 4;
              *(short *)((long)puVar17 + 0xc) = sVar13 + 8;
              *(short *)((long)puVar17 + 0x1c) = sVar13 + 8;
              uVar2 = *(uint *)(((unsigned char *)param_1) + 4);
            }
            if ((uVar2 >> 3 & 1) != 0) {
              sVar8 = (short)uVar18 + -4;
              uVar21 = uVar21 - 4;
              *(short *)((long)puVar17 + 0x14) = sVar8;
              *(short *)((long)puVar17 + 0x24) = sVar8;
            }
            *(uint *)(puVar17 + 2) = uVar25 & 0xff | (uVar29 & 0xff) << 8 | 0x7fc60000;
            uVar20 = *(uint *)lift_load(&PTR_SYSTEMCHAR_TEX_X_00bc0360, 0, 8);
            uVar30 = *puVar17;
            uVar18 = *(uint *)lift_load(&PTR_SYSTEMCHAR_TEX_Y_00bc2e00, 0, 8);
            *(ushort *)(puVar17 + 5) = (ushort)uVar21 & 0xff | (ushort)(uVar32 << 8);
            *(ushort *)(puVar17 + 4) = (ushort)uVar25 & 0xff | (ushort)(uVar32 << 8);
            *(uint *)(puVar17 + 3) =
                 uVar21 & 0xff | (uVar29 & 0xff) << 8 |
                 (uVar18 >> 4 & 0x10 | uVar20 >> 6 & 0xf) << 0x10;
            puVar27 = (ulong *)(*(ulong **)puVar15);
            uVar40 = puVar17[3];
            uVar39 = puVar17[2];
            uVar34 = puVar17[5];
            uVar33 = puVar17[4];
            puVar27[1] = puVar17[1];
            *puVar27 = uVar30;
            puVar27[3] = uVar40;
            puVar27[2] = uVar39;
            puVar27[5] = uVar34;
            puVar27[4] = uVar33;
            puVar16 = (decltype(puVar16))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
            **(ulong **)puVar15 =
                 *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar28 + (long)*(int *)puVar35 * 0xa00) &
                 0xfffffffffffffffc | **(ulong **)puVar15 & 3;
            iVar1 = *(int *)puVar35;
            uVar34 = *(ulong *)puVar15;
            local_80 = uVar14;
            uVar33 = *(ulong *)(puVar16 + lVar28 + (long)iVar1 * 0xa00);
            pDVar36 = (DR_TWIN *)(uVar34 + 0x30);
            *(DR_TWIN **)puVar15 = pDVar36;
            *(ulong *)(puVar16 + lVar28 + (long)iVar1 * 0xa00) =
                 uVar34 & 0xfffffffffffffffc | uVar33 & 3;
            xpLibgpu_SetTexWindow(pDVar36,(PS1_RECT *)&local_80);
            iVar1 = *(int *)puVar35;
            *(ulong *)(uVar34 + 0x30) =
                 *(ulong *)(puVar16 + lVar28 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc |
                 *(ulong *)(uVar34 + 0x30) & 3;
            lVar22 = *(long *)puVar15;
            *(ulong *)(puVar16 + lVar28 + (long)iVar1 * 0xa00) =
                 (ulong)pDVar36 & 0xfffffffffffffffc |
                 *(ulong *)(puVar16 + lVar28 + (long)iVar1 * 0xa00) & 3;
            *(long *)puVar15 = lVar22 + 0x10;
          }
          break;
        case (unsigned char)0x1:
          if (-0x11 < iVar1) {
            uVar38 = *(undefined8 *)(((unsigned char *)param_1) + 8);
            local_a0 = *(undefined8 *)param_1;
            local_90 = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
            sStack_94 = (short)((ulong)uVar38 >> 0x20);
            sStack_92 = (short)((ulong)uVar38 >> 0x30);
            uStack_98 = (undefined4)uVar38;
            _uStack_98 = CONCAT24(sStack_94 + sVar8,uStack_98);
            _uStack_98 = CONCAT26(sStack_92 + sVar10,_uStack_98);
            Camp_MessageOut((windowdata_tag *)&local_a0,(uchar)uVar38,0,'\0',0);
          }
          break;
        case (unsigned char)0x2:
          if (-0x11 < iVar1) {
            Camp_GetMessageToAscii(*(int *)(((unsigned char *)param_1) + 4),(char *)lift_load(&PTR_AsciiWork_00bc2ef0, 0, 8));
            uVar38 = *(undefined8 *)(((unsigned char *)param_1) + 8);
            local_a0 = *(undefined8 *)param_1;
            local_90 = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
            sStack_94 = (short)((ulong)uVar38 >> 0x20);
            sStack_92 = (short)((ulong)uVar38 >> 0x30);
            uStack_98 = (undefined4)uVar38;
            _uStack_98 = CONCAT24(sStack_94 + sVar8,uStack_98);
            _uStack_98 = CONCAT26(sStack_92 + sVar10,_uStack_98);
            Camp_Ascii8Out((windowdata_tag *)&local_a0,(char *)puVar35,0);
          }
          break;
        case (unsigned char)0x3:
          if (-0x11 < iVar1) {
            Camp_GetMessageToAscii(*(int *)(((unsigned char *)param_1) + 4),(char *)lift_load(&PTR_AsciiWork_00bc2ef0, 0, 8));
            uVar38 = *(undefined8 *)(((unsigned char *)param_1) + 8);
            local_a0 = *(undefined8 *)param_1;
            local_90 = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
            sStack_94 = (short)((ulong)uVar38 >> 0x20);
            sStack_92 = (short)((ulong)uVar38 >> 0x30);
            uStack_98 = (undefined4)uVar38;
            _uStack_98 = CONCAT24(sStack_94 + sVar8,uStack_98);
            _uStack_98 = CONCAT26(sStack_92 + sVar10,_uStack_98);
            Camp_Ascii16Out((windowdata_tag *)&local_a0,(char *)puVar35,0,'\0');
          }
          break;
        case (unsigned char)0x4:
          if ((-1 < (int)(uVar29 + (int)*(short *)(((unsigned char *)param_1) + 0x10))) &&
             (-1 < iVar1 + *(short *)(((unsigned char *)param_1) + 0x12))) {
            puVar17 = (ulong *)xpGetSPADAddress();
            uVar33 = (ulong)((int)uVar33 + 3);
            *(undefined4 *)(puVar17 + 1) = *(undefined4 *)(((unsigned char *)param_1) + 4);
            *(undefined1 *)((long)puVar17 + 0xb) = 0x50;
            *puVar17 = *puVar17 | 3;
            uVar19 = *(undefined4 *)(((unsigned char *)param_1) + 8);
            *(uint *)((long)puVar17 + 0xc) = uVar20;
            *(undefined4 *)(puVar17 + 2) = uVar19;
            uVar30 = puVar17[1];
            uVar34 = *puVar17;
            *(uint *)((long)puVar17 + 0x14) =
                 *(ushort *)(((unsigned char *)param_1) + 0x10) + uVar29 & 0xffff |
                 ((uint)*(ushort *)(((unsigned char *)param_1) + 0x12) + iVar1) * 0x10000;
LAB_0050403c:
            lVar22 = uVar33 * 8;
            puVar27 = (ulong *)(*(ulong **)puVar15);
            uVar33 = puVar17[2];
            puVar27[1] = uVar30;
            *puVar27 = uVar34;
            puVar27[2] = uVar33;
            puVar16 = (decltype(puVar16))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
            puVar35 = (decltype(puVar35))lift_load(&PTR_obi_00bc06b8, 0, 8);
            **(ulong **)puVar15 =
                 *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar22 + (long)*(int *)lift_load(&PTR_obi_00bc06b8, 0, 8) * 0xa00)
                 & 0xfffffffffffffffc | **(ulong **)puVar15 & 3;
            iVar1 = *(int *)puVar35;
            uVar33 = *(ulong *)puVar15;
            uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
            *(ulong *)puVar15 = uVar33 + 0x18;
            *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
                 uVar33 & 0xfffffffffffffffc | uVar34 & 3;
          }
          break;
        case (unsigned char)0x5:
          uVar38 = *(undefined8 *)(((unsigned char *)param_1) + 8);
          local_a0 = *(undefined8 *)param_1;
          local_90 = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
          sStack_94 = (short)((ulong)uVar38 >> 0x20);
          sStack_92 = (short)((ulong)uVar38 >> 0x30);
          uStack_98 = (undefined4)uVar38;
          _uStack_98 = CONCAT24(sStack_94 + sVar8,uStack_98);
          _uStack_98 = CONCAT26(sStack_92 + sVar10,_uStack_98);
          SystemCharOutMain((windowdata_tag *)&local_a0);
          break;
        case (unsigned char)0x6:
          if ((-1 < (int)(uVar29 + (int)*(short *)(((unsigned char *)param_1) + 0x10))) &&
             (-1 < iVar1 + *(short *)(((unsigned char *)param_1) + 0x12))) {
            puVar17 = (ulong *)xpGetSPADAddress();
            *(undefined4 *)(puVar17 + 1) = *(undefined4 *)(((unsigned char *)param_1) + 4);
            *(uint *)((long)puVar17 + 0xc) = uVar20;
            *(undefined1 *)((long)puVar17 + 0xb) = 0x60;
            *puVar17 = *puVar17 | 3;
            uVar30 = puVar17[1];
            uVar34 = *puVar17;
            *(undefined4 *)(puVar17 + 2) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
            goto LAB_0050403c;
          }
          break;
        case (unsigned char)0x7:
          uVar38 = *(undefined8 *)(((unsigned char *)param_1) + 8);
          local_a0 = *(undefined8 *)param_1;
          local_90 = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
          sStack_94 = (short)((ulong)uVar38 >> 0x20);
          sStack_92 = (short)((ulong)uVar38 >> 0x30);
          uStack_98 = (undefined4)uVar38;
          _uStack_98 = CONCAT24(sStack_94 + sVar8,uStack_98);
          _uStack_98 = CONCAT26(sStack_92 + sVar10,_uStack_98);
          ExplanationBoxOut((windowdata_tag *)&local_a0);
          break;
        case (unsigned char)0x8:
          puVar17 = (ulong *)xpGetSPADAddress();
          puVar27 = (ulong *)(*(ulong **)puVar15);
          *(undefined1 *)((long)puVar27 + 0xb) = 0xf7;
          *(undefined4 *)((long)puVar27 + 0xc) = 1;
          *puVar27 = *puVar27 & 0xfffffffffffffffc | 1;
          puVar16 = (decltype(puVar16))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
          puVar35 = (decltype(puVar35))lift_load(&PTR_obi_00bc06b8, 0, 8);
          lVar22 = (ulong)((uint)(byte)wVar4 << 3 | 5) * 8;
          *puVar27 = *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + lVar22 + (long)*(int *)lift_load(&PTR_obi_00bc06b8, 0, 8) * 0xa00) & 0xfffffffffffffffc
                     | 1;
          iVar23 = *(int *)puVar35;
          uVar33 = *(ulong *)(puVar16 + lVar22 + (long)iVar23 * 0xa00);
          *(long *)puVar15 = *(long *)puVar15 + 0x18;
          *(ulong *)(puVar16 + lVar22 + (long)iVar23 * 0xa00) =
               (ulong)puVar27 & 0xfffffffffffffffc | uVar33 & 3;
          *(undefined4 *)(puVar17 + 1) = 0;
          lVar28 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
          bVar5 = *(byte *)(lVar28 + 0x170);
          bVar6 = *(byte *)(lVar28 + 0x171);
          bVar7 = *(byte *)(lVar28 + 0x172);
          *puVar17 = *puVar17 | 3;
          uVar29 = (uint)bVar6 * 0x200 + 0x4000 | (uint)bVar5 * 2 + 0x40 |
                   (uint)bVar7 * 0x20000 + 0x400000;
          *(undefined4 *)(puVar17 + 3) = 0;
          *(uint *)(puVar17 + 2) = uVar29;
          *(uint *)(puVar17 + 4) = uVar29;
          *(undefined1 *)((long)puVar17 + 0xb) = 0x3a;
          iVar23 = *(int *)(((unsigned char *)param_1) + 4);
          if (iVar23 == 0) {
            iVar23 = (int)(((uint)*(ushort *)(((unsigned char *)param_1) + 0x10) +
                           (uint)(*(ushort *)(((unsigned char *)param_1) + 0x10) >> 0xf)) * 0x10000) >> 0x11;
          }
          sVar10 = (short)iVar23 + sVar13;
          *(short *)((long)puVar17 + 0xc) = sVar13;
          sVar11 = (short)iVar1;
          *(short *)((long)puVar17 + 0xe) = sVar11;
          *(short *)((long)puVar17 + 0x16) = sVar11;
          *(short *)((long)puVar17 + 0x1c) = sVar13;
          *(short *)((long)puVar17 + 0x14) = sVar10;
          sVar8 = *(short *)(((unsigned char *)param_1) + 0x12);
          *(short *)((long)puVar17 + 0x24) = sVar10;
          *(short *)((long)puVar17 + 0x1e) = sVar8 + sVar11;
          *(short *)((long)puVar17 + 0x26) = sVar8 + sVar11;
          puVar27 = (ulong *)(*(ulong **)puVar15);
          uVar34 = puVar17[1];
          uVar33 = *puVar17;
          uVar39 = puVar17[3];
          uVar30 = puVar17[2];
          puVar27[4] = puVar17[4];
          puVar27[1] = uVar34;
          *puVar27 = uVar33;
          puVar27[3] = uVar39;
          puVar27[2] = uVar30;
          **(ulong **)puVar15 =
               *(ulong *)(puVar16 + lVar22 + (long)*(int *)puVar35 * 0xa00) & 0xfffffffffffffffc |
               **(ulong **)puVar15 & 3;
          iVar1 = *(int *)puVar35;
          uVar33 = *(ulong *)puVar15;
          uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
          *(ulong *)puVar15 = uVar33 + 0x28;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               uVar33 & 0xfffffffffffffffc | uVar34 & 3;
          *(undefined4 *)(puVar17 + 4) = 0;
          sVar8 = *(short *)((long)puVar17 + 0xe) + -8;
          *(short *)((long)puVar17 + 0x26) = sVar8;
          *(short *)((long)puVar17 + 0x1e) = sVar8;
          uVar30 = *puVar17;
          uVar40 = puVar17[3];
          uVar39 = puVar17[2];
          uVar34 = puVar17[4];
          *(ulong *)(uVar33 + 0x30) = puVar17[1];
          *(ulong *)(uVar33 + 0x28) = uVar30;
          *(ulong *)(uVar33 + 0x40) = uVar40;
          *(ulong *)(uVar33 + 0x38) = uVar39;
          *(ulong *)(uVar33 + 0x48) = uVar34;
          *(ulong *)(uVar33 + 0x28) =
               *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc |
               *(ulong *)(uVar33 + 0x28) & 3;
          uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
          *(ulong *)puVar15 = uVar33 + 0x50;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               uVar33 + 0x28 & 0xfffffffffffffffc | uVar34 & 3;
          sVar8 = *(short *)(((unsigned char *)param_1) + 0x12) + sVar11;
          *(short *)((long)puVar17 + 0x16) = sVar8;
          *(short *)((long)puVar17 + 0xe) = sVar8;
          *(short *)((long)puVar17 + 0x26) = sVar8 + 8;
          *(short *)((long)puVar17 + 0x1e) = sVar8 + 8;
          uVar30 = puVar17[1];
          uVar34 = *puVar17;
          uVar40 = puVar17[3];
          uVar39 = puVar17[2];
          *(ulong *)(uVar33 + 0x70) = puVar17[4];
          *(ulong *)(uVar33 + 0x58) = uVar30;
          *(ulong *)(uVar33 + 0x50) = uVar34;
          *(ulong *)(uVar33 + 0x68) = uVar40;
          *(ulong *)(uVar33 + 0x60) = uVar39;
          *(ulong *)(uVar33 + 0x50) =
               *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc |
               *(ulong *)(uVar33 + 0x50) & 3;
          uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
          *(ulong *)puVar15 = uVar33 + 0x78;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               uVar33 + 0x50 & 0xfffffffffffffffc | uVar34 & 3;
          *(undefined1 *)((long)puVar17 + 0xb) = 0x3a;
          *(int *)(puVar17 + 4) = (int)(intptr_t)puVar17[2];
          *puVar17 = *puVar17 | 3;
          sVar8 = *(short *)(((unsigned char *)param_1) + 0x10);
          *(short *)((long)puVar17 + 0xe) = sVar11;
          *(short *)((long)puVar17 + 0x14) = sVar10;
          *(short *)((long)puVar17 + 0x16) = sVar11;
          *(short *)((long)puVar17 + 0xc) = sVar8 + sVar13;
          *(short *)((long)puVar17 + 0x1c) = sVar8 + sVar13;
          sVar8 = *(short *)(((unsigned char *)param_1) + 0x12);
          *(short *)((long)puVar17 + 0x24) = sVar10;
          *(short *)((long)puVar17 + 0x1e) = sVar8 + sVar11;
          *(short *)((long)puVar17 + 0x26) = sVar8 + sVar11;
          puVar27 = (ulong *)(*(ulong **)puVar15);
          uVar34 = puVar17[1];
          uVar33 = *puVar17;
          uVar39 = puVar17[3];
          uVar30 = puVar17[2];
          puVar27[4] = puVar17[4];
          puVar27[1] = uVar34;
          *puVar27 = uVar33;
          puVar27[3] = uVar39;
          puVar27[2] = uVar30;
          **(ulong **)puVar15 =
               *(ulong *)(puVar16 + lVar22 + (long)*(int *)puVar35 * 0xa00) & 0xfffffffffffffffc |
               **(ulong **)puVar15 & 3;
          iVar1 = *(int *)puVar35;
          uVar33 = *(ulong *)puVar15;
          uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
          *(ulong *)puVar15 = uVar33 + 0x28;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               uVar33 & 0xfffffffffffffffc | uVar34 & 3;
          *(undefined4 *)(puVar17 + 4) = 0;
          sVar8 = *(short *)((long)puVar17 + 0xe) + -8;
          *(short *)((long)puVar17 + 0x26) = sVar8;
          *(short *)((long)puVar17 + 0x1e) = sVar8;
          uVar30 = *puVar17;
          uVar40 = puVar17[3];
          uVar39 = puVar17[2];
          uVar34 = puVar17[4];
          *(ulong *)(uVar33 + 0x30) = puVar17[1];
          *(ulong *)(uVar33 + 0x28) = uVar30;
          *(ulong *)(uVar33 + 0x40) = uVar40;
          *(ulong *)(uVar33 + 0x38) = uVar39;
          *(ulong *)(uVar33 + 0x48) = uVar34;
          *(ulong *)(uVar33 + 0x28) =
               *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc |
               *(ulong *)(uVar33 + 0x28) & 3;
          uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
          *(ulong *)puVar15 = uVar33 + 0x50;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               uVar33 + 0x28 & 0xfffffffffffffffc | uVar34 & 3;
          sVar11 = *(short *)(((unsigned char *)param_1) + 0x12) + sVar11;
          *(short *)((long)puVar17 + 0x16) = sVar11;
          *(short *)((long)puVar17 + 0xe) = sVar11;
          *(short *)((long)puVar17 + 0x26) = sVar11 + 8;
          *(short *)((long)puVar17 + 0x1e) = sVar11 + 8;
          uVar30 = puVar17[1];
          uVar34 = *puVar17;
          uVar40 = puVar17[3];
          uVar39 = puVar17[2];
          *(ulong *)(uVar33 + 0x70) = puVar17[4];
          *(ulong *)(uVar33 + 0x58) = uVar30;
          *(ulong *)(uVar33 + 0x50) = uVar34;
          *(ulong *)(uVar33 + 0x68) = uVar40;
          *(ulong *)(uVar33 + 0x60) = uVar39;
          *(ulong *)(uVar33 + 0x50) =
               *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc |
               *(ulong *)(uVar33 + 0x50) & 3;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               uVar33 + 0x50 & 0xfffffffffffffffc |
               *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 3;
          puVar17 = (ulong *)(uVar33 + 0x78);
          *puVar17 = *puVar17 & 0xfffffffffffffffc | 1;
          *(undefined4 *)(uVar33 + 0x80) = 0xe1000220;
          *puVar17 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc | 1;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               (ulong)puVar17 & 0xfffffffffffffffc |
               *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 3;
          puVar17 = (ulong *)(uVar33 + 0x88);
          *(undefined1 *)(uVar33 + 0x93) = 0xf7;
          *(undefined4 *)(uVar33 + 0x94) = 0;
          *puVar17 = *puVar17 & 0xfffffffffffffffc | 1;
          *puVar17 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) & 0xfffffffffffffffc | 1;
          uVar34 = *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00);
          *(ulong *)puVar15 = uVar33 + 0xa0;
          *(ulong *)(puVar16 + lVar22 + (long)iVar1 * 0xa00) =
               (ulong)puVar17 & 0xfffffffffffffffc | uVar34 & 3;
        }
      }
      param_1 = (decltype(param_1))(((unsigned char *)param_1) + 0x14);
      wVar3 = (*(unsigned char *)param_1);
    } while (wVar3 != (unsigned char)0xff);
  }
  if (*(long *)(lVar12 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_MainWindowOut(0x403b1cUL, (void *)static_cast<void (*)(windowdata_tag *, int, int)>(&MainWindowOut));
