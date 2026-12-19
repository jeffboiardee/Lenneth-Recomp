#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00986d58 @ 0x986d58

unsigned long FUN_00986d58(long *param_1) LIFT_C_LABEL("FUN_00986d58");
unsigned long FUN_00986d58(long *param_1)

{
  uint uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  long *plVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  long lVar11;
  undefined1 *puVar12;
  byte *pbVar13;
  long lVar14;
  uint uVar15;
  long *plVar16;
  uint uVar17;
  byte *pbVar18;
  byte *pbVar19;
  uint local_14c;
  uint local_148;
  uint local_144;
  uint local_140;
  uint local_13c;
  uint local_138;
  uint local_134;
  uint local_130;
  uint local_12c;
  uint local_128;
  uint local_124;
  uint local_120;
  uint local_11c;
  uint local_118;
  byte abStack_108 [256];
  long local_8;
  
  plVar16 = (long *)param_1[5];
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  lVar14 = plVar16[1];
  puVar12 = (undefined1 *)*plVar16;
  if (lVar14 == 0) {
    iVar6 = lift_fcall((unsigned long)(plVar16[3]));
    if (iVar6 != 0) {
      puVar12 = (undefined1 *)*plVar16;
      lVar14 = plVar16[1];
      goto LAB_00986d98;
    }
LAB_009871e8:
    uVar9 = 0;
  }
  else {
LAB_00986d98:
    uVar2 = *puVar12;
    lVar14 = lVar14 + -1;
    if (lVar14 == 0) {
      iVar6 = lift_fcall((unsigned long)(plVar16[3]), param_1);
      if (iVar6 == 0) goto LAB_009871e8;
      puVar12 = (undefined1 *)*plVar16;
      lVar14 = plVar16[1];
    }
    else {
      puVar12 = (undefined1 *)(puVar12 + 1);
    }
    lVar14 = lVar14 + -1;
    pbVar19 = (byte *)(puVar12 + 1);
    lVar8 = (ulong)CONCAT11(uVar2,*puVar12) - 2;
    if (0x10 < lVar8) {
      do {
        if (lVar14 == 0) {
          iVar6 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar6 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1];
        }
        lVar11 = *param_1;
        bVar3 = *pbVar19;
        uVar15 = (uint)bVar3;
        *(uint *)(lVar11 + 0x2c) = uVar15;
        *(undefined4 *)(lVar11 + 0x28) = 0x52;
        lift_icall((void *)(*param_1 + 8), param_1,1);
        if (lVar14 == 1) {
          iVar6 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar6 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          uVar17 = (uint)*pbVar19;
          if (lVar14 == 0) goto LAB_00987280;
LAB_00986e40:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_118 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = uVar17 + local_118;
          if (lVar14 != 0) goto LAB_00986e58;
LAB_009872ac:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_11c = (uint)*pbVar19;
          iVar6 = iVar6 + local_11c;
          if (lVar14 == 0) goto LAB_009872d8;
LAB_00986e70:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_120 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_120;
          if (lVar14 != 0) goto LAB_00986e88;
LAB_00987304:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_124 = (uint)*pbVar19;
          iVar6 = iVar6 + local_124;
          if (lVar14 == 0) goto LAB_00987330;
LAB_00986ea0:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_128 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_128;
          if (lVar14 != 0) goto LAB_00986eb8;
LAB_0098735c:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_12c = (uint)*pbVar19;
          iVar6 = iVar6 + local_12c;
          if (lVar14 == 0) goto LAB_00987388;
LAB_00986ed0:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_130 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_130;
          if (lVar14 != 0) goto LAB_00986ee8;
LAB_009873b4:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_134 = (uint)*pbVar19;
          iVar6 = iVar6 + local_134;
          if (lVar14 == 0) goto LAB_009873e0;
LAB_00986f00:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_138 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_138;
          if (lVar14 != 0) goto LAB_00986f18;
LAB_0098740c:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_13c = (uint)*pbVar19;
          iVar6 = iVar6 + local_13c;
          if (lVar14 == 0) goto LAB_00987438;
LAB_00986f30:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_140 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_140;
          if (lVar14 != 0) goto LAB_00986f48;
LAB_00987464:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_144 = (uint)*pbVar19;
          iVar6 = iVar6 + local_144;
          if (lVar14 == 0) goto LAB_00987490;
LAB_00986f60:
          pbVar19 = (byte *)(pbVar19 + 1);
          lVar14 = lVar14 + -1;
          local_148 = (uint)*pbVar19;
          iVar6 = iVar6 + local_148;
          if (lVar14 != 0) goto LAB_00986f78;
LAB_009874bc:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_14c = (uint)*pbVar19;
          iVar6 = iVar6 + local_14c;
          if (lVar14 == 0) goto LAB_009874e8;
LAB_00986f90:
          pbVar13 = (byte *)(pbVar19 + 1);
        }
        else {
          pbVar19 = (byte *)(pbVar19 + 1);
          lVar14 = lVar14 + -2;
          uVar17 = (uint)*pbVar19;
          if (lVar14 != 0) goto LAB_00986e40;
LAB_00987280:
          iVar6 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar6 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_118 = (uint)*pbVar19;
          iVar6 = uVar17 + local_118;
          if (lVar14 == 0) goto LAB_009872ac;
LAB_00986e58:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_11c = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_11c;
          if (lVar14 != 0) goto LAB_00986e70;
LAB_009872d8:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_120 = (uint)*pbVar19;
          iVar6 = iVar6 + local_120;
          if (lVar14 == 0) goto LAB_00987304;
LAB_00986e88:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_124 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_124;
          if (lVar14 != 0) goto LAB_00986ea0;
LAB_00987330:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_128 = (uint)*pbVar19;
          iVar6 = iVar6 + local_128;
          if (lVar14 == 0) goto LAB_0098735c;
LAB_00986eb8:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_12c = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_12c;
          if (lVar14 != 0) goto LAB_00986ed0;
LAB_00987388:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_130 = (uint)*pbVar19;
          iVar6 = iVar6 + local_130;
          if (lVar14 == 0) goto LAB_009873b4;
LAB_00986ee8:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_134 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_134;
          if (lVar14 != 0) goto LAB_00986f00;
LAB_009873e0:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_138 = (uint)*pbVar19;
          iVar6 = iVar6 + local_138;
          if (lVar14 == 0) goto LAB_0098740c;
LAB_00986f18:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_13c = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_13c;
          if (lVar14 != 0) goto LAB_00986f30;
LAB_00987438:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_140 = (uint)*pbVar19;
          iVar6 = iVar6 + local_140;
          if (lVar14 == 0) goto LAB_00987464;
LAB_00986f48:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_144 = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_144;
          if (lVar14 != 0) goto LAB_00986f60;
LAB_00987490:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar19 = (byte *)*plVar16;
          lVar14 = plVar16[1] + -1;
          local_148 = (uint)*pbVar19;
          iVar6 = iVar6 + local_148;
          if (lVar14 == 0) goto LAB_009874bc;
LAB_00986f78:
          pbVar19 = (byte *)(pbVar19 + 1);
          local_14c = (uint)*pbVar19;
          lVar14 = lVar14 + -1;
          iVar6 = iVar6 + local_14c;
          if (lVar14 != 0) goto LAB_00986f90;
LAB_009874e8:
          iVar7 = lift_fcall((unsigned long)(plVar16[3]), param_1);
          if (iVar7 == 0) goto LAB_009871e8;
          pbVar13 = (byte *)*plVar16;
          lVar14 = plVar16[1];
        }
        lVar11 = *param_1;
        pbVar19 = (byte *)(pbVar13 + 1);
        bVar4 = *pbVar13;
        *(uint *)(lVar11 + 0x30) = local_118;
        lVar14 = lVar14 + -1;
        *(uint *)(lVar11 + 0x34) = local_11c;
        uVar1 = iVar6 + (uint)bVar4;
        *(uint *)(lVar11 + 0x38) = local_120;
        *(uint *)(lVar11 + 0x3c) = local_124;
        *(uint *)(lVar11 + 0x40) = local_128;
        *(uint *)(lVar11 + 0x44) = local_12c;
        *(uint *)(lVar11 + 0x48) = local_130;
        *(undefined4 *)(lVar11 + 0x28) = 0x58;
        *(uint *)(lVar11 + 0x2c) = uVar17;
        lift_icall((void *)(lVar11 + 8), param_1,2);
        lVar11 = *param_1;
        *(uint *)(lVar11 + 0x2c) = local_134;
        *(uint *)(lVar11 + 0x30) = local_138;
        *(uint *)(lVar11 + 0x34) = local_13c;
        *(uint *)(lVar11 + 0x38) = local_140;
        *(uint *)(lVar11 + 0x3c) = local_144;
        *(uint *)(lVar11 + 0x40) = local_148;
        *(uint *)(lVar11 + 0x48) = (uint)bVar4;
        *(uint *)(lVar11 + 0x44) = local_14c;
        *(undefined4 *)(lVar11 + 0x28) = 0x58;
        lift_icall((void *)(lVar11 + 8), param_1,2);
        if ((0x100 < uVar1) || (lVar8 + -0x11 < (long)(int)uVar1)) {
          puVar10 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar10 + 5) = 9;
          lift_fcall((unsigned long)(*puVar10), param_1);
        }
        memset(abStack_108,0,0x100);
        if (uVar1 != 0) {
          pbVar13 = (byte *)(abStack_108);
          do {
            if (lVar14 == 0) {
              iVar6 = lift_fcall((unsigned long)(plVar16[3]), param_1);
              if (iVar6 == 0) goto LAB_009871e8;
              pbVar19 = (byte *)*plVar16;
              lVar14 = plVar16[1];
            }
            lVar14 = lVar14 + -1;
            pbVar18 = (byte *)(pbVar13 + 1);
            *pbVar13 = *pbVar19;
            pbVar19 = (byte *)(pbVar19 + 1);
            pbVar13 = (byte *)(pbVar18);
          } while (pbVar18 != abStack_108 + (ulong)(uVar1 - 1) + 1);
        }
        lVar8 = (lVar8 + -0x11) - (long)(int)uVar1;
        if ((bVar3 >> 4 & 1) == 0) {
          lVar11 = (long)(int)(uint)bVar3 + 0x1d;
        }
        else {
          uVar15 = bVar3 - 0x10;
          lVar11 = (long)(int)uVar15 + 0x21;
        }
        plVar5 = (long *)(param_1 + lVar11);
        if (3 < uVar15) {
          lVar11 = *param_1;
          *(uint *)(lVar11 + 0x2c) = uVar15;
          *(undefined4 *)(lVar11 + 0x28) = 0x1f;
          lift_icall((void *)(*param_1), param_1);
        }
        puVar12 = (undefined1 *)*plVar5;
        if (puVar12 == (undefined1 *)0x0) {
          puVar12 = (undefined1 *)jpeg_alloc_huff_table(param_1);
          *plVar5 = (long)puVar12;
        }
        puVar12[2] = (undefined1)local_118;
        puVar12[3] = (undefined1)local_11c;
        puVar12[4] = (undefined1)local_120;
        puVar12[5] = (undefined1)local_124;
        puVar12[6] = (undefined1)local_128;
        puVar12[7] = (undefined1)local_12c;
        puVar12[8] = (undefined1)local_130;
        puVar12[9] = (undefined1)local_134;
        puVar12[10] = (undefined1)local_138;
        puVar12[0xb] = (undefined1)local_13c;
        puVar12[0xc] = (undefined1)local_140;
        puVar12[0xd] = (undefined1)local_144;
        puVar12[0xe] = (undefined1)local_148;
        puVar12[0xf] = (undefined1)local_14c;
        *puVar12 = 0;
        puVar12[1] = (char)uVar17;
        puVar12[0x10] = bVar4;
        memcpy((void *)(*plVar5 + 0x11),abStack_108,0x100);
      } while (0x10 < lVar8);
    }
    if (lVar8 != 0) {
      puVar10 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar10 + 5) = 0xc;
      lift_fcall((unsigned long)(*puVar10), param_1);
    }
    *plVar16 = (long)pbVar19;
    uVar9 = 1;
    plVar16[1] = lVar14;
  }
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}

static lift_fn_register lift_reg_FUN_00986d58_886d58(0x886d58UL, (void *)static_cast<unsigned long (*)(long *)>(&FUN_00986d58));
