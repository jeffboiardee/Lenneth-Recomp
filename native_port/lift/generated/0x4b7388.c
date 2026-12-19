#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004b7b2c(unsigned int *, unsigned int *);
// addWidthPreEx @ 0x4b7388

/* WARNING: Removing unreachable block (ram,0x004b7920) */
/* FontCharResource_ChFontTable_addWidthPreEx(unsigned int, float, bool) const */

float __thiscall
FontCharResource_ChFontTable_addWidthPreEx(ChFontTable *self,uint param_1,float param_2,bool param_3)

{
  uint uVar1;
  long lVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  uint uVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  long local_a0;
  
  lVar2 = tpidr_el0;
  local_a0 = *(long *)(lVar2 + 0x28);
  uVar1 = *(uint *)self;
  if ((DAT_00c241d8 & 1) == 0) {
    DAT_00c241d8 = 1;
    FUN_004b7b2c((unsigned int *)(&DAT_00bf5a38), (unsigned int *)(&cornerNameTable));
  }
  puVar8 = (uint *)&DAT_00bf5a38;
  if (uVar1 != 0) {
    uVar5 = 0;
    uVar6 = 0x66;
    do {
      uVar9 = uVar6;
      do {
        uVar6 = uVar9;
        puVar8 = (uint *)&DAT_00bf5a38;
        if (uVar6 <= uVar5) goto LAB_004b7458;
        uVar9 = (uVar5 - 1) + uVar6 >> 1;
        puVar8 = (uint *)(&DAT_00bf5a38 + (ulong)uVar9 * 0xc);
      } while (uVar1 < *puVar8);
      uVar5 = uVar9 + 1;
    } while (*puVar8 < uVar1);
  }
LAB_004b7458:
  puVar7 = (uint *)&DAT_00bf5a38;
  if (param_1 != 0) {
    uVar5 = 0;
    uVar6 = 0x66;
    do {
      uVar9 = uVar6;
      do {
        uVar6 = uVar9;
        puVar7 = (uint *)&DAT_00bf5a38;
        if (uVar6 <= uVar5) goto LAB_004b74b4;
        uVar9 = (uVar5 - 1) + uVar6 >> 1;
        puVar7 = (uint *)(&DAT_00bf5a38 + (ulong)uVar9 * 0xc);
      } while (param_1 < *puVar7);
      uVar5 = uVar9 + 1;
    } while (*puVar7 < param_1);
  }
LAB_004b74b4:
  uVar6 = puVar8[1];
  uVar5 = 0x2e;
  if (uVar1 != 0x30fb) {
    uVar5 = uVar1;
  }
  fVar12 = param_2 * 0.075;
  fVar13 = param_2 * 0.15;
  uVar1 = 0x2e;
  if (param_1 != 0x30fb) {
    uVar1 = param_1;
  }
  uVar9 = uVar6 & 0x49002;
  if (uVar9 == 0) {
    fVar11 = 0.0;
    if ((uVar6 & 0x24801) == 0) goto LAB_004b76b8;
    if (uVar1 == uVar5) {
      if ((int)uVar5 < 0x7c) {
        if ((0x28 < uVar5 - 0x21) || ((1L << ((ulong)(uVar5 - 0x21) & 0x3f) & 0x10046002801U) == 0))
        goto LAB_004b767c;
      }
      else if ((uVar5 != 0x7c) && ((uVar5 != 0x2026 && (uVar5 != 0x30fb)))) goto LAB_004b767c;
    }
    else {
LAB_004b767c:
      if ((uVar6 & 1) == 0) {
        fVar11 = 0.0;
        if ((~puVar7[2] & (uVar6 & 0x24801) >> 9) != 0) {
          fVar11 = fVar12 + 0.0;
        }
      }
      else if ((uVar1 != 0x2e) || (*(int *)self != 0x21)) {
        fVar11 = fVar12 + 0.0;
      }
    }
    goto LAB_004b76b8;
  }
  if (uVar1 == uVar5) {
    fVar11 = 0.0;
    if ((int)uVar5 < 0x7c) {
      if ((0x28 < uVar5 - 0x21) || ((1L << ((ulong)(uVar5 - 0x21) & 0x3f) & 0x10046002801U) == 0))
      goto LAB_004b759c;
    }
    else if ((uVar5 != 0x7c) && ((uVar5 != 0x2026 && (uVar5 != 0x30fb)))) goto LAB_004b759c;
  }
  else {
LAB_004b759c:
    if (((uVar6 >> 0x1d & 1) != 0) && (param_3)) {
      if (uVar1 >> 8 < 0xff) {
        if (uVar1 < 0x7f) {
          iVar3 = isalnum(uVar1);
          if (iVar3 != 0) goto LAB_004b7608;
        }
        else if (0x3002 < uVar1) {
LAB_004b7608:
          fVar11 = param_2 * 0.25 + 0.0;
          goto LAB_004b76b8;
        }
      }
      else if ((0xff0 < uVar1 >> 4) &&
              ((uVar1 < 0xff1a ||
               ((0xff20 < uVar1 && ((uVar1 < 0xff3b || (uVar1 - 0xff41 < 0x1a))))))))
      goto LAB_004b7608;
    }
    if ((uVar6 >> 1 & 1) == 0) {
      fVar11 = 0.0;
      if ((~puVar7[2] & uVar9 >> 9) != 0) {
        fVar11 = 0.0 - fVar12;
        if ((~puVar7[2] & uVar9 >> 10) != 0) {
          fVar11 = 0.0;
        }
        fVar11 = fVar13 + fVar11;
      }
    }
    else {
      fVar11 = fVar13 + 0.0;
    }
  }
LAB_004b76b8:
  uVar9 = uVar6 & 0x9200000;
  fVar10 = fVar11;
  if (uVar9 == 0) {
    if (((uVar6 & 0x4900000) != 0) &&
       ((uVar9 = (uVar6 & 0x4900000) >> 0x12, 0x7e < uVar5 || (iVar3 = isalpha(uVar5), iVar3 == 0)))
       ) {
      uVar4 = puVar7[2];
LAB_004b7724:
      fVar10 = fVar11 - fVar12;
      if ((uVar9 & (uVar4 ^ 0xffffffff)) != 0) {
        fVar10 = fVar11;
      }
    }
  }
  else if ((0x7e < uVar5) || (iVar3 = isalpha(uVar5), iVar3 == 0)) {
    uVar4 = puVar7[2];
    if ((uVar9 >> 0x12 & (uVar4 ^ 0xffffffff)) != 0) {
      uVar9 = uVar9 >> 0x13;
      goto LAB_004b7724;
    }
    fVar10 = fVar11 - fVar13;
  }
  uVar4 = puVar7[2];
  uVar9 = uVar4 & 0x49002;
  if (uVar9 == 0) {
    if ((uVar4 & 0x24801) == 0) goto LAB_004b7924;
    if (uVar1 == uVar5) {
      if ((int)uVar5 < 0x7c) {
        if ((uVar5 - 0x21 < 0x29) && ((1L << ((ulong)(uVar5 - 0x21) & 0x3f) & 0x10046002801U) != 0))
        goto LAB_004b7924;
      }
      else if ((uVar5 == 0x7c) || ((uVar5 == 0x2026 || (uVar5 == 0x30fb)))) goto LAB_004b7924;
    }
    fVar11 = fVar12;
    if ((uVar4 & 1) == 0) {
      if (((~uVar6 & (uVar4 & 0x24801) >> 9) != 0) && ((uVar1 != 0x2e || (*(int *)self != 0x21)))) {
        fVar10 = fVar12 + fVar10;
      }
      goto LAB_004b7924;
    }
  }
  else {
    if (uVar1 == uVar5) {
      if ((int)uVar5 < 0x7c) {
        if ((uVar5 - 0x21 < 0x29) && ((1L << ((ulong)(uVar5 - 0x21) & 0x3f) & 0x10046002801U) != 0))
        goto LAB_004b7924;
      }
      else if ((uVar5 == 0x7c) || ((uVar5 == 0x2026 || (uVar5 == 0x30fb)))) goto LAB_004b7924;
    }
    if (((uVar4 >> 0x1d & 1) != 0) && (param_3)) {
      if (uVar5 >> 8 < 0xff) {
        if (uVar5 < 0x7f) {
          iVar3 = isalnum(uVar5);
          if (iVar3 != 0) goto LAB_004b7854;
        }
        else if (0x3002 < uVar5) {
LAB_004b7854:
          if ((uVar1 - 0x3001 < 2) || ((uVar1 == 0xff1f || (uVar1 == 0x3f)))) {
            fVar10 = param_2 * 0.35 + fVar10;
          }
          else {
            fVar10 = param_2 * 0.25 + fVar10;
          }
          goto LAB_004b7924;
        }
      }
      else if ((0xff0 < uVar5 >> 4) &&
              ((uVar5 < 0xff1a ||
               ((0xff20 < uVar5 && ((uVar5 < 0xff3b || (uVar5 - 0xff41 < 0x1a))))))))
      goto LAB_004b7854;
    }
    fVar11 = fVar13;
    if ((uVar4 >> 1 & 1) == 0) {
      if ((~uVar6 & uVar9 >> 9) != 0) {
        fVar11 = fVar10 - fVar12;
        if ((~uVar6 & uVar9 >> 10) != 0) {
          fVar11 = fVar10;
        }
        fVar10 = fVar13 + fVar11;
      }
      goto LAB_004b7924;
    }
  }
  fVar10 = fVar11 + fVar10;
LAB_004b7924:
  uVar9 = uVar4 & 0x9200000;
  fVar11 = fVar10;
  if (uVar9 == 0) {
    if (((uVar4 & 0x4900000) != 0) &&
       ((((0x7e < uVar1 || (iVar3 = isalpha(uVar1), iVar3 == 0)) &&
         (((uVar4 & 0x4900000) >> 0x12 & (uVar6 ^ 0xffffffff)) == 0)) &&
        (uVar5 != 0x79 || uVar1 != 0x71)))) {
      fVar11 = fVar10 - fVar12;
    }
  }
  else if ((0x7e < uVar1) || (iVar3 = isalpha(uVar1), iVar3 == 0)) {
    if ((uVar9 >> 0x12 & (uVar6 ^ 0xffffffff)) == 0) {
      fVar11 = fVar10 - fVar13;
    }
    else {
      fVar11 = fVar10 - fVar12;
      if ((~uVar6 & uVar9 >> 0x13) != 0) {
        fVar11 = fVar10;
      }
    }
  }
  if ((uVar1 != 0x71) && (uVar5 == 0x6a)) {
    fVar11 = fVar11 + (float)(int)*(short *)(((unsigned char *)self) + 0x10);
  }
  if ((uVar1 - 0x3001 < 2) || (uVar1 == 0x3f)) {
    uStack_b8 = 0;
    local_c0 = 0;
    uStack_a8 = 0;
    uStack_b0 = 0;
    uStack_d8 = 0;
    local_e0 = 0;
    uStack_c8 = 0;
    uStack_d0 = 0;
    uStack_f8 = 0;
    local_100 = 0;
    uStack_e8 = 0;
    uStack_f0 = 0;
    uStack_118 = 0;
    local_120 = 0;
    uStack_108 = 0;
    uStack_110 = 0;
    Utf8Helper_setUtf8Ch(uVar1,(char *)&local_e0);
    Utf8Helper_setUtf8Ch(uVar5,(char *)&local_120);
  }
  if (*(long *)(lVar2 + 0x28) != local_a0) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return fVar11;
}


static lift_fn_register lift_reg_FontCharResource_ChFontTable_addWidthPreEx(0x3b7388UL, (void *)static_cast<float (*)(ChFontTable *, uint, float, bool)>(&FontCharResource_ChFontTable_addWidthPreEx));
