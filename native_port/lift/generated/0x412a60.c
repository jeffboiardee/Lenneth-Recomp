#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reload @ 0x412a60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_SsEffectRenderV2_reload() */

void __thiscall ss_SsEffectRenderV2_reload(SsEffectRenderV2 *self)

{
  undefined *puVar1;
  undefined8 *puVar2;
  uint uVar3;
  int iVar4;
  long lVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  long *plVar8;
  void *__s;
  SsEffectEmitter *pSVar9;
  long *plVar10;
  long lVar11;
  ulong uVar12;
  ulong uVar13;
  long *plVar14;
  long *plVar15;
  ulong uVar16;
  long lVar17;
  long lVar18;
  void *this_00;
  SsEffectNode *pSVar19;
  long lVar20;
  unsigned char SVar21;
  SsEffectEmitter *local_80;
  long local_78;
  
  lVar5 = tpidr_el0;
  local_78 = *(long *)(lVar5 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x58) = 0;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x18), self);
  this_00 = (void *)
            (((unsigned char *)self) + 0x10);
  plVar10 = (long *)(*(long **)this_00);
  plVar14 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
  if (plVar14 != plVar10) {
    uVar12 = 0;
    plVar8 = (long *)*plVar10;
    plVar15 = (long *)(plVar14);
    while( true ) {
      plVar14 = (long *)(plVar10);
      if (plVar8 != (long *)0x0) {
        lift_icall((void *)(*plVar8 + 8), (void *)plVar8);
        plVar14 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
        plVar15 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
      }
      uVar12 = uVar12 + 1;
      if ((ulong)((long)plVar15 - (long)plVar14 >> 3) <= uVar12) break;
      plVar8 = (long *)plVar14[uVar12];
      plVar10 = (long *)(plVar14);
    }
  }
  lVar20 = *(long *)(((unsigned char *)self) + 8);
  *(long **)(((unsigned char *)self) + 0x18) = plVar14;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = *(undefined8 *)(((unsigned char *)self) + 0x28);
  *(float *)(((unsigned char *)self) + 0x50) = (float)*(int *)(lVar20 + 0x68) / 100.0;
  *(float *)(((unsigned char *)self) + 0x54) = (float)*(int *)(lVar20 + 0x6c) / 100.0;
  lVar11 = *(long *)(lVar20 + 0x18) - *(long *)(lVar20 + 0x10);
  uVar12 = lVar11 >> 1;
  if ((ulong)(lVar11 >> 3) >> 0x3e != 0) {
    uVar12 = 0xffffffffffffffff;
  }
  __s = operator_new__(uVar12);
  memset(__s,0,*(long *)(lVar20 + 0x18) - *(long *)(lVar20 + 0x10) >> 1);
  uVar7 = (decltype(uVar7))lift_load(&_UNK_009ca4d8, 0, 8);
  uVar6 = (decltype(uVar6))lift_load(&_DAT_009ca4d0, 0, 8);
  lVar11 = *(long *)(lVar20 + 0x10);
  SVar21 = (unsigned char)0x0;
  if (*(long *)(lVar20 + 0x18) != lVar11) {
    SVar21 = (unsigned char)0x0;
    uVar12 = 0;
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc2c30) + 0x10;
    do {
      pSVar19 = (SsEffectNode *)(*(SsEffectNode **)(lVar11 + uVar12 * 8));
      if (*(int *)(((unsigned char *)pSVar19) + 0x30) == 1) {
        pSVar9 = (SsEffectEmitter *)(lift_new(0x220));
        *(undefined **)pSVar9 = puVar1;
        *(undefined4 *)(((unsigned char *)pSVar9) + 8) = 1;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x10) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x18) = 0;
                    /* try { // try from 00412c0c to 00412c0f has its CatchHandler @ 00412ef4 */
        cocos2d_Rect_Rect((Rect *)(((unsigned char *)pSVar9) + 0x20));
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x7c) = 0xf0000000f;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x74) = uVar7;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x6c) = uVar6;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x38) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x40) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x30) = 0;
        *(undefined4 *)(((unsigned char *)pSVar9) + 0x48) = 0xffffffff;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x58) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x60) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x50) = 0;
        ((unsigned char *)pSVar9)[0x84] = (unsigned char)0x0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x98) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0xa0) = 0xffffffffffffffff;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0xbc) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 200) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0xd0) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x105) = 0xffffffffffffffff;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x10e) = 0xffffffffffffffff;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x118) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x14c) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 300) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x134) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1d0) = 18000;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x198) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 400) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1a8) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1a0) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1b8) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1b0) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1c0) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1d8) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x1e0) = 0;
        *(undefined4 *)(((unsigned char *)pSVar9) + 0x1f0) = 0xffffffff;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x208) = 0;
        *(undefined8 *)(((unsigned char *)pSVar9) + 0x184) = 0x1d95;
        iVar4 = *(int *)(((unsigned char *)pSVar19) + 0x2c);
        uVar13 = (ulong)iVar4;
        *(int *)(((unsigned char *)pSVar9) + 0x1f0) = iVar4;
        if (iVar4 != 0) {
          uVar3 = *(uint *)(*(long *)(*(long *)(lVar20 + 0x10) + uVar13 * 8) + 0x2c);
          uVar13 = (ulong)uVar3;
          *(uint *)(((unsigned char *)pSVar9) + 0x1f0) = uVar3;
        }
        uVar16 = -(uVar13 >> 0x1f & 1) & 0xfffffffc00000000 | (uVar13 & 0xffffffff) << 2;
        iVar4 = *(int *)((long)__s + uVar16);
        *(int *)((long)__s + uVar16) = iVar4 + 1;
        local_80 = (SsEffectEmitter *)(pSVar9);
        if (iVar4 < 10) {
          if ((int)uVar13 != 0) {
            iVar4 = *(int *)(*(long *)(*(long *)(lVar20 + 0x10) + (long)(int)uVar13 * 8) + 0x2c);
            if ((iVar4 != 0) &&
               (0 < *(int *)(*(long *)(*(long *)(lVar20 + 0x10) + (long)iVar4 * 8) + 0x2c)))
            goto LAB_00412bac;
          }
          ss_SsEffectRenderV2_initEmitter(self,pSVar9,pSVar19);
          puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
          if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x20)) {
            lift_vector_push_back<SsEffectEmitter*>(this_00,&local_80);
          }
          else {
            *puVar2 = (undefined8)(local_80);
            *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar2 + 1;
          }
          SVar21 = (unsigned char)((byte)SVar21 | ((unsigned char *)local_80)[0x84] != (unsigned char)0x0);
        }
        else {
LAB_00412bac:
          *(unsigned char *)((char *)((unsigned char *)self) + 0x88) = 0x1;
          lift_icall((void *)(*(long *)((unsigned char *)pSVar9) + 8), pSVar9);
          local_80 = (SsEffectEmitter *)0x0;
        }
      }
      else {
        local_80 = (SsEffectEmitter *)0x0;
        puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
        if ((void *)puVar2 < *(undefined8 **)(((unsigned char *)self) + 0x20)) {
          *puVar2 = (undefined8)(0);
          *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar2 + 1;
        }
        else {
          lift_vector_push_back<SsEffectEmitter*>(this_00,&local_80);
        }
      }
      lVar11 = *(long *)(lVar20 + 0x10);
      uVar12 = uVar12 + 1;
    } while (uVar12 < (ulong)(*(long *)(lVar20 + 0x18) - lVar11 >> 3));
  }
  operator_delete__(__s);
  plVar14 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
  ((unsigned char *)self)[0x70] = SVar21;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  if (*(long **)(((unsigned char *)self) + 0x18) != plVar14) {
    uVar12 = 0;
    lVar11 = *plVar14;
    while( true ) {
      if (lVar11 != 0) {
        *(int *)(lVar11 + 0x218) = (int)uVar12;
        lVar20 = uVar12 * 8;
        SsEffectEmitter_precalculate2(*(SsEffectEmitter **)(*(long *)this_00 + lVar20));
        lVar11 = *(long *)(*(long *)this_00 + lVar20);
        if (*(int *)(lVar11 + 0x1f0) == 0) {
          *(undefined8 *)(lVar11 + 0x1e8) = 0;
          lVar11 = *(long *)(*(long *)(((unsigned char *)self) + 0x10) + lVar20);
          *(long *)(lVar11 + 0x208) =
               (long)(*(int *)(lVar11 + 0x7c) + *(int *)(lVar11 + 0x6c) + *(int *)(lVar11 + 0x80));
        }
        else {
          lVar18 = (long)*(int *)(lVar11 + 0x1f0) * 8;
          *(undefined8 *)(lVar11 + 0x1e8) = *(undefined8 *)(*(long *)this_00 + lVar18);
          lVar17 = *(long *)(*(long *)(((unsigned char *)self) + 0x10) + lVar20);
          lVar11 = *(long *)(*(long *)(((unsigned char *)self) + 0x10) + lVar18);
          *(long *)(lVar17 + 0x208) =
               (long)(*(int *)(lVar17 + 0x7c) + *(int *)(lVar17 + 0x6c) + *(int *)(lVar17 + 0x80) +
                      *(int *)(lVar11 + 0x6c) + *(int *)(lVar11 + 0x7c) + *(int *)(lVar11 + 0x80));
        }
        puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x30));
        if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x38)) {
          lift_vector_push_back<SsEffectEmitter*>((void *)
                     (((unsigned char *)self) + 0x28),(SsEffectEmitter **)(*(long *)(((unsigned char *)self) + 0x10) + lVar20));
        }
        else {
          *puVar2 = (undefined8)(*(SsEffectEmitter **)(*(long *)(((unsigned char *)self) + 0x10) + lVar20));
          *(undefined8 **)(((unsigned char *)self) + 0x30) = puVar2 + 1;
        }
        plVar14 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
        if (*(ulong *)(((unsigned char *)self) + 0x68) < *(ulong *)(plVar14[uVar12] + 0x208)) {
          *(ulong *)(((unsigned char *)self) + 0x68) = *(ulong *)(plVar14[uVar12] + 0x208);
        }
      }
      uVar12 = uVar12 + 1;
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x18) - (long)plVar14 >> 3) <= uVar12) break;
      lVar11 = plVar14[uVar12];
    }
  }
  local_80 = (SsEffectEmitter *)lift_load(&PTR_compare_priority_00bc3a88, 0, 8);
  std::__sort<bool(*&)(SsEffectEmitter*,SsEffectEmitter*),SsEffectEmitter**>
            (*(SsEffectEmitter ***)(((unsigned char *)self) + 0x28),*(SsEffectEmitter ***)(((unsigned char *)self) + 0x30),
             (_func_bool_SsEffectEmitter_ptr_SsEffectEmitter_ptr *)&local_80);
  if (*(long *)(lVar5 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_reload(0x312a60UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_reload));
