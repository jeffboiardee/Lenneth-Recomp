#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CreateAtom @ 0x40ec78

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_SsEffectRenderer_CreateAtom(unsigned int, SsEffectRenderAtom*, SsEffectNode*) */

SsEffectRenderer * __thiscall
ss_SsEffectRenderer_CreateAtom(SsEffectRenderer *self,uint param_1,SsEffectRenderAtom *param_2,SsEffectNode *param_3)

{
  ulong uVar1;
  undefined8 *puVar2;
  char *pcVar3;
  long lVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  CMersenneTwister *this_00;
  long *plVar7;
  long lVar8;
  long lVar9;
  SsEffectRenderer *this_01;
  int iVar10;
  SsEffectRenderer *pSVar11;
  SsEffectRenderer *pSVar12;
  SsEffectRenderer *pSVar13;
  undefined8 uVar14;
  lift_vreg auVar15;
  SsEffectRenderer *local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  pSVar11 = (SsEffectRenderer *)(((unsigned char *)self) + 0x137a60);
  if (*(int *)(((unsigned char *)param_3) + 0x30) == 1) {
    lVar8 = (long)*(int *)pSVar11;
    if ((*(int *)pSVar11 < 0x400) && (*(int *)(((unsigned char *)self) + 0x137a68) < 0x100)) {
      pSVar13 = (SsEffectRenderer *)(((unsigned char *)self) + lVar8 * 0x110 + 0xe0);
      if (*(long *)pSVar13 == 0) {
        this_00 = (CMersenneTwister *)(lift_new(0x40));
        uVar6 = (decltype(uVar6))lift_load(&_UNK_009ca378, 0, 8);
        uVar5 = (decltype(uVar5))lift_load(&_DAT_009ca370, 0, 8);
        uVar14 = (decltype(uVar14))lift_load(&DAT_009ca350, 0, 8);
        *(undefined4 *)(((unsigned char *)this_00) + 8) = 0x9908b0df;
        *(undefined8 *)this_00 = uVar14;
        *(undefined8 *)(((unsigned char *)this_00) + 0x18) = uVar6;
        *(undefined8 *)(((unsigned char *)this_00) + 0x10) = uVar5;
        *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
        *(undefined8 *)(((unsigned char *)this_00) + 0x28) = 0;
        *(undefined8 *)(((unsigned char *)this_00) + 0x30) = 0;
                    /* try { // try from 0040ee44 to 0040ee4f has its CatchHandler @ 0040f114 */
        lift_vector_append<unsigned long>((void *)(((unsigned char *)this_00) + 0x20),
                   0x270);
        uStack_78 = (decltype(uStack_78))lift_load(&_UNK_009ca488, 0, 8);
        uStack_80 = (decltype(uStack_80))lift_load(&_DAT_009ca480, 0, 8);
        uStack_88 = (decltype(uStack_88))lift_load(&_UNK_009ca478, 0, 8);
        local_90 = (decltype(local_90))lift_load(&_DAT_009ca470, 0, 8);
        *(int *)(((unsigned char *)this_00) + 0x38) = *(int *)((unsigned char *)this_00) + 1;
                    /* try { // try from 0040ee6c to 0040ee7b has its CatchHandler @ 0040f110 */
        CMersenneTwister_init_by_array(this_00,(ulong *)&local_90,4);
        *(CMersenneTwister **)pSVar13 = this_00;
      }
      uVar14 = (decltype(uVar14))NEON_fmov(0x3f800000,4);
      *(undefined2 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x58) = 1;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x5c) = 0x41200000;
      *(undefined4 *)(((unsigned char *)self) + lVar8 * 0x110 + 100) = 0x3f800000;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x30) = 0;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x38) = 0;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x40) = uVar14;
      ((unsigned char *)self)[lVar8 * 0x110 + 0x5a] = (unsigned char)0x0;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x120) = 0;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0xf4) = 0;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0xec) = 0;
      *(undefined4 *)(((unsigned char *)self) + lVar8 * 0x110 + 0xfc) = 0;
      ((unsigned char *)self)[lVar8 * 0x110 + 0x128] = (unsigned char)0x1;
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0xd8) = 0;
      *(undefined4 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x104) = 0;
      this_01 = (SsEffectRenderer *)(((unsigned char *)self) + lVar8 * 0x110 + 0x28);
      *(int *)pSVar11 = *(int *)((unsigned char *)pSVar11) + 1;
      pSVar12 = (SsEffectRenderer *)(((unsigned char *)self) + lVar8 * 0x110 + 0x50);
      *(SsEffectNode **)pSVar12 = param_3;
      *(SsEffectRenderAtom **)(((unsigned char *)self) + lVar8 * 0x110 + 0x48) = param_2;
      SsEffectRenderEmitter_setMySeed((SsEffectRenderEmitter *)this_01,param_1);
      iVar10 = *(int *)pSVar11 % 9;
      if (0 < iVar10) {
        do {
          CMersenneTwister_genrand_uint32(*(CMersenneTwister **)pSVar13);
          iVar10 = iVar10 + -1;
        } while (iVar10 != 0);
      }
      SsEffectFunctionExecuter_initalize((SsEffectBehavior *)(*(long *)((unsigned char *)pSVar12) + 0x38),(SsEffectRenderEmitter *)this_01);
      lVar9 = *(long *)pSVar12;
      uVar14 = *(undefined8 *)(lVar9 + 0x60);
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x88) = *(undefined8 *)(lVar9 + 0x68);
      *(undefined8 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x80) = uVar14;
      cocos2d_Rect_assign((Rect *)(((unsigned char *)self) + lVar8 * 0x110 + 0x90),(Rect *)(lVar9 + 0x70));
      if (((unsigned char *)self) + lVar8 * 0x110 + 0x80 == (unsigned char *)(lVar9 + 0x60)) {
        *(undefined4 *)(((unsigned char *)self) + lVar8 * 0x110 + 0xb8) = *(undefined4 *)(lVar9 + 0x98);
      }
      else {
        uVar1 = *(ulong *)(lVar9 + 0x88);
        pcVar3 = (char *)(*(char **)(lVar9 + 0x90));
        if ((*(byte *)(lVar9 + 0x80) & 1) == 0) {
          pcVar3 = (char *)(lVar9 + 0x81);
          uVar1 = (ulong)(*(byte *)(lVar9 + 0x80) >> 1);
        }
        lift_string_assign((lift_string *)
                 (((unsigned char *)self) + lVar8 * 0x110 + 0xa0),pcVar3,uVar1);
        *(undefined4 *)(((unsigned char *)self) + lVar8 * 0x110 + 0xb8) = *(undefined4 *)(lVar9 + 0x98);
        uVar1 = (ulong)(*(byte *)(lVar9 + 0xa0) >> 1);
        pcVar3 = (char *)(lVar9 + 0xa1);
        if ((*(byte *)(lVar9 + 0xa0) & 1) != 0) {
          uVar1 = *(ulong *)(lVar9 + 0xa8);
          pcVar3 = (char *)(*(char **)(lVar9 + 0xb0));
        }
        lift_string_assign((lift_string *)
                 (((unsigned char *)self) + lVar8 * 0x110 + 0xc0),pcVar3,uVar1);
      }
      *(undefined4 *)(((unsigned char *)self) + lVar8 * 0x110 + 0x78) = *(undefined4 *)(*(long *)((unsigned char *)pSVar12) + 0xe8);
      puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x137a98));
      if ((void *)puVar2 < *(undefined8 **)(((unsigned char *)self) + 0x137aa0)) {
        *puVar2 = (undefined8)(this_01);
        *(undefined8 **)(((unsigned char *)self) + 0x137a98) = puVar2 + 1;
      }
      else {
        local_90 = (SsEffectRenderer *)(this_01);
        lift_vector_push_back<SsEffectRenderAtom*>((void
                    *)(((unsigned char *)self) + 0x137a90),(SsEffectRenderAtom **)&local_90);
      }
      puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x137ab0));
      if ((void *)puVar2 < *(undefined8 **)(((unsigned char *)self) + 0x137ab8)) {
        *puVar2 = (undefined8)(this_01);
        *(undefined8 **)(((unsigned char *)self) + 0x137ab0) = puVar2 + 1;
        local_90 = (SsEffectRenderer *)(this_01);
      }
      else {
        local_90 = (SsEffectRenderer *)(this_01);
        lift_vector_push_back<SsEffectRenderAtom*>((void
                    *)(((unsigned char *)self) + 0x137aa8),(SsEffectRenderAtom **)&local_90);
      }
      iVar10 = *(int *)(((unsigned char *)self) + 0x137a68);
      if (iVar10 < 0x100) {
        pSVar11 = (SsEffectRenderer *)(((unsigned char *)self) + (long)iVar10 * 0x38 + 0x134228);
        *(int *)(((unsigned char *)self) + 0x137a68) = iVar10 + 1;
        *(SsEffectNode **)(((unsigned char *)self) + (long)iVar10 * 0x38 + 0x134238) = param_3;
      }
      else {
        pSVar11 = (SsEffectRenderer *)0x0;
      }
      *(SsEffectRenderer **)(((unsigned char *)self) + lVar8 * 0x110 + 0x130) = pSVar11;
      plVar7 = (long *)(lift_new(0x18));
      plVar7[1] = (long)(((unsigned char *)self) + 0x137ac0);
      plVar7[2] = (long)pSVar11;
      lVar8 = *(long *)(((unsigned char *)self) + 0x137ac0);
      *plVar7 = lVar8;
      *(long **)(lVar8 + 8) = plVar7;
      *(long **)(((unsigned char *)self) + 0x137ac0) = plVar7;
      *(long *)(((unsigned char *)self) + 0x137ad0) = *(long *)(((unsigned char *)self) + 0x137ad0) + 1;
      goto LAB_0040ed90;
    }
  }
  else if ((*(int *)(((unsigned char *)param_3) + 0x30) == 2) && (iVar10 = *(int *)(((unsigned char *)self) + 0x137a64), iVar10 < 0x1000))
  {
    this_01 = (SsEffectRenderer *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44138);
    *(undefined2 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44168) = 1;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x4416c) = 0x41200000;
    uVar14 = (decltype(uVar14))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44150) = uVar14;
    auVar15 = NEON_fmov_v(0x3f800000,4);
    *(undefined4 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44174) = 0x3f800000;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44140) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44148) = 0;
    ((unsigned char *)self)[(long)iVar10 * 0xf0 + 0x4416a] = (unsigned char)0x0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441a8) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441b0) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441a0) = 0;
    *(undefined4 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441b8) = 0;
    *(long *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441d0) = LIFT_LANE(auVar15, 8, 8);
    *(long *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441c8) = LIFT_LANE(auVar15, 0, 8);
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44208) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44210) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44200) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441d8) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x441e0) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44220) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44190) = 0;
    *(undefined8 *)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44180) = 0;
    *(int *)(((unsigned char *)self) + 0x137a64) = *(int *)(((unsigned char *)self) + 0x137a64) + 1;
    *(SsEffectRenderAtom **)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44158) = param_2;
    *(SsEffectNode **)(((unsigned char *)self) + (long)iVar10 * 0xf0 + 0x44160) = param_3;
    plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x137a98));
    if (plVar7 < *(long **)(((unsigned char *)self) + 0x137aa0)) {
      *plVar7 = (long)this_01;
      *(long **)(((unsigned char *)self) + 0x137a98) = plVar7 + 1;
    }
    else {
      local_90 = (SsEffectRenderer *)(this_01);
      lift_vector_push_back<SsEffectRenderAtom*>((void *)
                 (((unsigned char *)self) + 0x137a90),(SsEffectRenderAtom **)&local_90);
    }
    plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0x137ab0));
    if (plVar7 < *(long **)(((unsigned char *)self) + 0x137ab8)) {
      *plVar7 = (long)this_01;
      *(long **)(((unsigned char *)self) + 0x137ab0) = plVar7 + 1;
      local_90 = (SsEffectRenderer *)(this_01);
    }
    else {
      local_90 = (SsEffectRenderer *)(this_01);
      lift_vector_push_back<SsEffectRenderAtom*>((void *)
                 (((unsigned char *)self) + 0x137aa8),(SsEffectRenderAtom **)&local_90);
    }
    lVar9 = *(long *)(((unsigned char *)param_2) + 0x108);
    plVar7 = (long *)(lift_new(0x18));
    plVar7[1] = lVar9 + 0x20;
    plVar7[2] = (long)this_01;
    lVar8 = *(long *)(lVar9 + 0x20);
    *plVar7 = lVar8;
    *(long **)(lVar8 + 8) = plVar7;
    *(long **)(lVar9 + 0x20) = plVar7;
    *(long *)(lVar9 + 0x30) = *(long *)(lVar9 + 0x30) + 1;
    goto LAB_0040ed90;
  }
  this_01 = (SsEffectRenderer *)0x0;
LAB_0040ed90:
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return this_01;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_CreateAtom(0x30ec78UL, (void *)static_cast<SsEffectRenderer * (*)(SsEffectRenderer *, uint, SsEffectRenderAtom *, SsEffectNode *)>(&ss_SsEffectRenderer_CreateAtom));
