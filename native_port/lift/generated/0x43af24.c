#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initDrawTexts @ 0x43af24

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionLicense_initDrawTexts() */

void __thiscall CMenuOptionLicense_initDrawTexts(CMenuOptionLicense *self)

{
  undefined *puVar1;
  ulong uVar2;
  ulong uVar3;
  undefined8 *puVar4;
  long lVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  lift_vreg auVar9;
  float fVar10;
  
  Title_InitTitleFldDB();
  *(ulong *)(((unsigned char *)self) + 0xcc) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0xd4))) /
                (float)(*(ulong *)DAT_009de188 >> 0x20),
                lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0xd4)) / (float)DAT_009de188);
  ScrollModule_setScrollAreaHeight(*(ScrollModule **)(((unsigned char *)self) + 0x80),
             (int)((float)(ulong)((*(long *)(((unsigned char *)self) + 0x98) - *(long *)(((unsigned char *)self) + 0x90) >> 3) *
                                 -0x5555555555555555) * 24.0 + 24.0));
  lVar5 = *(long *)(((unsigned char *)self) + 0x80);
  iVar6 = (int)(*(float *)(((unsigned char *)self) + 0xcc) *
               (*(float *)(lVar5 + 0xbc) - *(float *)(lVar5 + 0xc4) * 0.5));
  *(int *)(((unsigned char *)self) + 0xdc) = iVar6;
  iVar7 = (int)(*(float *)(((unsigned char *)self) + 0xd0) *
               ((719.0 - *(float *)(lVar5 + 0xc0)) - *(float *)(lVar5 + 200) * 0.5));
  *(int *)(((unsigned char *)self) + 0xe0) = iVar7;
  iVar8 = (int)(*(float *)(((unsigned char *)self) + 0xcc) * *(float *)(lVar5 + 0xc4));
  *(int *)(((unsigned char *)self) + 0xe4) = iVar8;
  LIFT_LANE(auVar9, 4, 4) = iVar7;
  LIFT_LANE(auVar9, 0, 4) = iVar6;
  LIFT_LANE(auVar9, 8, 4) = iVar8;
  LIFT_LANE(auVar9, 12, 4) = (int)(*(float *)(((unsigned char *)self) + 0xd0) * *(float *)(lVar5 + 200));
  auVar9 = NEON_scvtf(auVar9,4);
  fVar10 = (float)_DAT_009de170;
  uVar2 = *(ulong *)_DAT_009de170 >> 0x20;
  uVar3 = *(ulong *)_UNK_009de178 >> 0x20;
  *(int *)(((unsigned char *)self) + 0xe4) = (int)(LIFT_LANE(auVar9, 8, 4) + (float)_UNK_009de178);
  *(int *)(((unsigned char *)self) + 0xe8) = (int)(LIFT_LANE(auVar9, 12, 4) + lift_f32lo((uint64_t)(uVar3)));
  *(int *)(((unsigned char *)self) + 0xdc) = (int)(LIFT_LANE(auVar9, 0, 4) + fVar10);
  *(int *)(((unsigned char *)self) + 0xe0) = (int)(LIFT_LANE(auVar9, 4, 4) + lift_f32lo((uint64_t)(uVar2)));
  if (*(int *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x1c) == 4) {
    puVar4 = (undefined8 *)Camp_GetActionBuffer();
    puVar1 = (decltype(puVar1))lift_load(&PTR_actionDrawLicense_00bc4db8, 0, 8);
  }
  else {
    if (*(int *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x1c) != 1) {
      return;
    }
    puVar4 = (undefined8 *)Title_GetActionBuffer();
    puVar1 = (decltype(puVar1))lift_load(&PTR_actionDrawLicense_00bc4db8, 0, 8);
  }
  *(uint64_t *)&PTR_actionDrawLicense_00bc4db8 = (uint64_t)(puVar1);
  if (puVar4 != (undefined8 *)0x0) {
    puVar4[2] = (undefined8)(self);
    *puVar4 = (undefined8)(puVar1);
  }
  *(undefined8 **)(((unsigned char *)self) + 0x88) = puVar4;
  return;
}


static lift_fn_register lift_reg_CMenuOptionLicense_initDrawTexts(0x33af24UL, (void *)static_cast<void (*)(CMenuOptionLicense *)>(&CMenuOptionLicense_initDrawTexts));
