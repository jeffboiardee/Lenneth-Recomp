#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x40fc78

/* WARNING: Removing unreachable block (ram,0x0040ff48) */
/* ss_SsEffectRenderer_update(float) */

void __thiscall ss_SsEffectRenderer_update(SsEffectRenderer *self,float param_1)

{
  SsEffectRenderer *pSVar1;
  undefined4 uVar2;
  long lVar3;
  long lVar4;
  long *plVar5;
  long lVar6;
  long *plVar7;
  long *plVar8;
  ulong uVar9;
  ulong uVar10;
  float fVar11;
  undefined4 in_register_00005004;
  undefined8 uVar12;
  undefined *local_60;
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  if ((((unsigned char *)self)[0x11] != (unsigned char)0x0) || (((unsigned char *)self)[0x10] == (unsigned char)0x0))
  goto LAB_0040fcac;
  pSVar1 = (SsEffectRenderer *)(((unsigned char *)self) + 0x137a70);
  lVar4 = *(long *)pSVar1;
  if (lVar4 == 0) goto LAB_0040fcac;
  lVar6 = *(long *)(((unsigned char *)self) + 0x137a88);
  *(float *)(((unsigned char *)self) + 0x137a84) = param_1;
  if (lVar6 != 0) {
    uVar2 = *(undefined4 *)(lVar6 + 0xe4);
    uVar12 = (decltype(uVar12))NEON_fmov(0x3f800000,4);
    *(undefined8 *)(((unsigned char *)self) + 0x18) = *(undefined8 *)(lVar6 + 0xdc);
    *(undefined4 *)(((unsigned char *)self) + 0x20) = uVar2;
    *(undefined8 *)(lVar4 + 8) = 0;
    *(undefined4 *)(lVar4 + 0x10) = 0;
    *(undefined4 *)(*(long *)((unsigned char *)pSVar1) + 0x14) = 0;
    *(undefined8 *)(*(long *)((unsigned char *)pSVar1) + 0x18) = uVar12;
    *(undefined4 *)(*(long *)((unsigned char *)pSVar1) + 0x44) = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x137a88) + 0xf0);
  }
  plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x137a90));
  plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x137a98));
  if ((long)plVar5 - (long)plVar8 == 0) {
    lVar4 = 0;
    if (plVar8 != plVar5) {
LAB_0040fe74:
      lVar6 = *plVar8;
      if (*(char *)(lVar6 + 0x31) == '\0') {
        do {
          do {
            plVar8 = (long *)(plVar8 + 1);
            if (plVar8 == plVar5) {
              plVar7 = (long *)(plVar5);
              goto LAB_0040ff28;
            }
            lVar6 = *plVar8;
          } while (*(char *)(lVar6 + 0x31) == '\0');
          if (*(char *)(lVar6 + 0x30) == '\0') goto LAB_0040fed4;
          fVar11 = *(float *)(lVar6 + 0x3c);
joined_r0x0040fe90:
        } while (0.0 < fVar11);
        *(undefined1 *)(lVar6 + 0x30) = 0;
      }
      else if (*(char *)(lVar6 + 0x30) != '\0') {
        fVar11 = *(float *)(lVar6 + 0x3c);
        goto joined_r0x0040fe90;
      }
    }
  }
  else {
    plVar7 = (long *)*plVar8;
    uVar9 = (long)plVar5 - (long)plVar8 >> 3;
    lift_icall((void *)(*plVar7 + 0x10), plVar7);
    lift_icall((void *)(*plVar7 + 0x38), plVar7);
    if (1 < uVar9) {
      uVar10 = 1;
      do {
        plVar8 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x137a90) + uVar10 * 8));
        lift_icall((void *)(*plVar8 + 0x10), plVar8);
        lift_icall((void *)(*plVar8 + 0x38), plVar8);
        uVar10 = uVar10 + 1;
      } while (uVar10 < uVar9);
    }
    plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x137a90));
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x137a98));
    lVar4 = 0;
    lVar6 = (long)plVar5 - (long)plVar8;
    if (lVar6 != 0) {
      uVar9 = 0;
      while( true ) {
        plVar8 = (long *)plVar8[uVar9];
        if ((char)plVar8[6] != '\0') {
          if (((plVar8[4] != 0) && (*(float *)(plVar8[4] + 0x3c) <= 0.0)) ||
             (*(float *)((long)plVar8 + 0x3c) <= 0.0)) {
            lift_icall((void *)(*plVar8 + 0x20), CONCAT44(in_register_00005004,param_1),plVar8);
          }
          else {
            lift_icall((void *)(*plVar8 + 0x20), CONCAT44(in_register_00005004,param_1),plVar8);
            lift_icall((void *)(*plVar8 + 0x18), plVar8,self);
          }
          lVar4 = lVar4 + 1;
        }
        uVar9 = uVar9 + 1;
        if ((ulong)(lVar6 >> 3) <= uVar9) break;
        plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x137a90));
      }
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x137a90));
      plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x137a98));
    }
    if (plVar8 != plVar5) goto LAB_0040fe74;
  }
LAB_0040fed4:
  plVar7 = (long *)(plVar8);
  if (plVar8 != plVar5) {
joined_r0x0040fee4:
    plVar8 = (long *)(plVar8 + 1);
    if (plVar8 != plVar5) {
      lVar6 = *plVar8;
      if (*(char *)(lVar6 + 0x31) != '\0') goto code_r0x0040ff08;
      goto LAB_0040feec;
    }
  }
LAB_0040ff28:
  if (plVar7 != *(long **)(((unsigned char *)self) + 0x137a98)) {
    *(long **)(((unsigned char *)self) + 0x137a98) = plVar7;
  }
  local_60 = (decltype(local_60))lift_load(&PTR_compare_priority_00bc5520, 0, 8);
  std::list<SsEffectDrawBatch*,std::allocator<SsEffectDrawBatch*>>::
  __sort<bool(*)(SsEffectDrawBatch*,SsEffectDrawBatch*)>
            (*(undefined8 *)(((unsigned char *)self) + 0x137ac8),((unsigned char *)self) + 0x137ac0,*(undefined8 *)(((unsigned char *)self) + 0x137ad0),
             &local_60);
  if ((lVar4 == 0) && (((unsigned char *)self)[0x12] != (unsigned char)0x0)) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x20), self);
  }
LAB_0040fcac:
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
code_r0x0040ff08:
  if (*(char *)(lVar6 + 0x30) != '\0') {
    if (0.0 < *(float *)(lVar6 + 0x3c)) {
LAB_0040feec:
      *plVar7 = lVar6;
      plVar7 = (long *)(plVar7 + 1);
    }
    else {
      *(undefined1 *)(lVar6 + 0x30) = 0;
    }
  }
  goto joined_r0x0040fee4;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_update(0x30fc78UL, (void *)static_cast<void (*)(SsEffectRenderer *, float)>(&ss_SsEffectRenderer_update));
