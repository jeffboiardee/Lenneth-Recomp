#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawSolidCircle @ 0x7efc3c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* cocos2d_DrawNode_drawSolidCircle(cocos2d::Vec2 const&, float, float, unsigned int, float,
   float, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawSolidCircle(DrawNode *self,Vec2 *param_1,float param_2,float param_3,uint param_4,float param_5,
          float param_6,Color4F *param_7)

{
  long lVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  ulong *puVar5;
  float *pfVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  float *__s;
  float fVar10;
  int iVar11;
  int iVar13;
  int iVar14;
  lift_vreg auVar12;
  int iVar15;
  float fVar16;
  float fVar17;
  float local_a8;
  float fStack_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  float local_8c;
  float local_88;
  float local_84;
  alignas(8) unsigned char aCStack_80[0x10];
  long local_70;
  
  lVar1 = tpidr_el0;
  local_70 = *(long *)(lVar1 + 0x28);
  uVar9 = (ulong)param_4;
  puVar5 = (ulong *)(operator_new__(uVar9 * 8 + 8,(nothrow_t *)PTR_nothrow_00bc58f0));
  if (puVar5 == (ulong *)0x0) goto LAB_007eff1c;
  __s = (float *)(puVar5 + 1);
  *puVar5 = uVar9;
  if (param_4 != 0) {
    fVar10 = 6.2831855 / (float)param_4;
    memset(__s,0,uVar9 * 8);
    fVar16 = *(float *)param_1;
    fVar17 = *(float *)(((unsigned char *)param_1) + 4);
    if (param_4 < 4) {
      uVar8 = 0;
    }
    else {
      uVar8 = uVar9 & 0xfffffffc;
      pfVar6 = (float *)(__s);
      uVar7 = uVar8;
      iVar11 = (decltype(iVar11))lift_load(&_DAT_009dde20, 0, 8);
      iVar13 = (decltype(iVar13))lift_load(&_UNK_009dde24, 0, 8);
      iVar14 = (decltype(iVar14))lift_load(&_UNK_009dde28, 0, 8);
      iVar15 = (decltype(iVar15))lift_load(&_UNK_009dde2c, 0, 8);
      do {
        LIFT_LANE(auVar12, 4, 4) = iVar13;
        LIFT_LANE(auVar12, 0, 4) = iVar11;
        LIFT_LANE(auVar12, 8, 4) = iVar14;
        LIFT_LANE(auVar12, 12, 4) = iVar15;
        auVar12 = NEON_ucvtf(auVar12,4);
        sincosf(fVar10 * LIFT_LANE(auVar12, 0, 4) + param_3,&local_9c,&local_a0);
        fVar2 = local_a0;
        sincosf(fVar10 * LIFT_LANE(auVar12, 4, 4) + param_3,&local_94,&local_98);
        fVar3 = local_98;
        sincosf(fVar10 * LIFT_LANE(auVar12, 8, 4) + param_3,&local_8c,&local_90);
        fVar4 = local_90;
        sincosf(fVar10 * LIFT_LANE(auVar12, 12, 4) + param_3,&local_84,&local_88);
        uVar7 = uVar7 - 4;
        *pfVar6 = fVar2 * param_2 * param_5 + fVar16;
        pfVar6[1] = local_9c * param_2 * param_6 + fVar17;
        pfVar6[2] = fVar3 * param_2 * param_5 + fVar16;
        pfVar6[3] = local_94 * param_2 * param_6 + fVar17;
        pfVar6[4] = fVar4 * param_2 * param_5 + fVar16;
        pfVar6[5] = local_8c * param_2 * param_6 + fVar17;
        pfVar6[6] = local_88 * param_2 * param_5 + fVar16;
        pfVar6[7] = local_84 * param_2 * param_6 + fVar17;
        pfVar6 = (float *)(pfVar6 + 8);
        iVar11 = iVar11 + 4;
        iVar13 = iVar13 + 4;
        iVar14 = iVar14 + 4;
        iVar15 = iVar15 + 4;
      } while (uVar7 != 0);
      if (uVar8 == uVar9) goto LAB_007efee0;
    }
    pfVar6 = (float *)((long)puVar5 + uVar8 * 8 + 0xc);
    do {
      sincosf(fVar10 * (float)(uVar8 & 0xffffffff) + param_3,&fStack_a4,&local_a8);
      uVar8 = uVar8 + 1;
      pfVar6[-1] = local_a8 * param_2 * param_5 + fVar16;
      *pfVar6 = fStack_a4 * param_2 * param_6 + fVar17;
      pfVar6 = (float *)(pfVar6 + 2);
    } while (uVar9 != uVar8);
  }
LAB_007efee0:
  cocos2d_Color4F_Color4F((Color4F *)aCStack_80,0.0,0.0,0.0,0.0);
  cocos2d_DrawNode_drawPolygon(self,(Vec2 *)__s,param_4,param_7,0.0,(Color4F *)aCStack_80);
  operator_delete__(puVar5);
LAB_007eff1c:
  if (*(long *)(lVar1 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawSolidCircle(0x6efc3cUL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, float, float, uint, float, float, Color4F *)>(&cocos2d_DrawNode_drawSolidCircle));
