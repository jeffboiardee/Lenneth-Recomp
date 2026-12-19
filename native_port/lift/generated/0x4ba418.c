#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// windowUpdate4Line @ 0x4ba418

/* CommonDialogWindowBase_windowUpdate4Line(CommonDialogWindowBase::PARTS_DATA*, int) */

void __thiscall
CommonDialogWindowBase_windowUpdate4Line(CommonDialogWindowBase *self,PARTS_DATA *param_1,int param_2)

{
  long lVar1;
  float *pfVar2;
  long lVar3;
  long *plVar4;
  undefined8 *puVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float local_98;
  float fStack_94;
  float local_90;
  float local_8c;
  long local_88;
  
  lVar1 = tpidr_el0;
  local_88 = *(long *)(lVar1 + 0x28);
  plVar4 = (long *)(*(long **)param_1);
  puVar5 = (undefined8 *)**(undefined8 **)(((unsigned char *)self) + 8);
  cocos2d_Size_Size((Size *)&local_90);
  switch(param_2) {
  case 4:
    lift_assign_blob((Size *)&local_90,(Size *)(((unsigned char *)param_1) + 0x10));
    pfVar2 = (float *)lift_icall((void *)(*(long *)*puVar5 + 0x158), *puVar5);
    fVar10 = *pfVar2;
    fVar6 = (float)lift_icall((void *)(*(long *)*puVar5 + 0xd0), (long *)*puVar5);
    fVar7 = (float)lift_icall((void *)(*(long *)*puVar5 + 0xe0), *puVar5);
    fVar8 = (float)lift_icall((void *)(*(long *)puVar5[4] + 0xd0), puVar5[4]);
    fVar9 = (float)lift_icall((void *)(*(long *)*puVar5 + 0xd0), *puVar5);
    fVar9 = (fVar8 - fVar9) - fVar10;
    fVar11 = ABS(*(float *)(((unsigned char *)self) + 0x24) - (*(float *)(((unsigned char *)self) + 0x24) + *(float *)(((unsigned char *)self) + 0x2c) * 0.5)
                );
    lVar3 = lift_icall((void *)(*(long *)*puVar5 + 0x158), *puVar5);
    fVar8 = *(float *)(lVar3 + 4);
    lift_icall((void *)(*plVar4 + 0x480), plVar4,*(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24));
    local_98 = fVar10 + fVar6;
    fStack_94 = fVar7;
    if (fVar8 <= fVar11) {
                    /* try { // try from 004ba8c4 to 004ba8cf has its CatchHandler @ 004ba964 */
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_98);
LAB_004ba8f0:
      lVar3 = *plVar4;
      fVar8 = 1.0;
    }
    else {
                    /* try { // try from 004ba564 to 004ba56f has its CatchHandler @ 004ba974 */
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_98);
      lVar3 = *plVar4;
      fVar8 = (fVar11 + 0.5) / fVar8;
    }
    break;
  case 5:
    lift_assign_blob((Size *)&local_90,(Size *)(((unsigned char *)param_1) + 0x10));
    pfVar2 = (float *)lift_icall((void *)(*(long *)*puVar5 + 0x158), *puVar5);
    fVar10 = *pfVar2;
    fVar6 = (float)lift_icall((void *)(*(long *)puVar5[8] + 0xd0), (long *)puVar5[8]);
    fVar7 = (float)lift_icall((void *)(*(long *)puVar5[8] + 0xe0), puVar5[8]);
    fVar8 = (float)lift_icall((void *)(*(long *)puVar5[0xc] + 0xd0), puVar5[0xc]);
    fVar9 = (float)lift_icall((void *)(*(long *)puVar5[8] + 0xd0), puVar5[8]);
    fVar9 = (fVar8 - fVar9) - fVar10;
    fVar8 = ABS(*(float *)(((unsigned char *)self) + 0x24) - (*(float *)(((unsigned char *)self) + 0x24) + *(float *)(((unsigned char *)self) + 0x2c) * 0.5))
    ;
    lVar3 = lift_icall((void *)(*(long *)puVar5[8] + 0x158), puVar5[8]);
    fVar11 = *(float *)(lVar3 + 4);
    lift_icall((void *)(*plVar4 + 0x480), plVar4,*(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24));
    if (fVar11 <= fVar8) {
      local_98 = fVar10 + fVar6;
                    /* try { // try from 004ba8e4 to 004ba8ef has its CatchHandler @ 004ba960 */
      fStack_94 = fVar7;
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_98);
      goto LAB_004ba8f0;
    }
    local_98 = fVar10 + fVar6;
    fStack_94 = *(float *)(((unsigned char *)self) + 0x24) + -0.5;
                    /* try { // try from 004ba834 to 004ba83f has its CatchHandler @ 004ba96c */
    lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_98);
    lVar3 = *plVar4;
    fVar8 = fVar8 / fVar11;
    break;
  case 6:
    lift_assign_blob((Size *)&local_90,(Size *)(((unsigned char *)param_1) + 0x10));
    pfVar2 = (float *)lift_icall((void *)(*(long *)puVar5[4] + 0x158), puVar5[4]);
    fVar12 = *pfVar2;
    fVar6 = (float)lift_icall((void *)(*(long *)puVar5[4] + 0xd0), (long *)puVar5[4]);
    fVar7 = (float)lift_icall((void *)(*(long *)puVar5[4] + 0xe0), puVar5[4]);
    fVar8 = (float)lift_icall((void *)(*(long *)puVar5[4] + 0xe0), puVar5[4]);
    fVar9 = (float)lift_icall((void *)(*(long *)puVar5[0xc] + 0xe0), puVar5[0xc]);
    fVar10 = *(float *)(((unsigned char *)self) + 0x2c);
    fVar11 = *(float *)(((unsigned char *)self) + 0x24);
    lVar3 = lift_icall((void *)(*(long *)puVar5[4] + 0x158), puVar5[4]);
    if (*(float *)(lVar3 + 4) <= ABS(fVar11 - (fVar11 + fVar10 * 0.5))) {
      fVar9 = (fVar8 - fVar9) - fVar12;
      fVar8 = 1.0;
      if (0.0 <= fVar9) {
        fVar8 = fVar9;
      }
      lift_icall((void *)(*plVar4 + 0x480), plVar4,*(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24));
      lift_icall((void *)(*plVar4 + 0x90), 0x3f800000,fVar8 / local_8c,plVar4);
      fStack_94 = fVar7 - fVar12;
                    /* try { // try from 004ba684 to 004ba68f has its CatchHandler @ 004ba970 */
      local_98 = fVar6;
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_98);
      goto switchD_004ba48c_default;
    }
    goto LAB_004ba73c;
  case 7:
    lift_assign_blob((Size *)&local_90,(Size *)(((unsigned char *)param_1) + 0x10));
    pfVar2 = (float *)lift_icall((void *)(*(long *)*puVar5 + 0x158), *puVar5);
    fVar12 = *pfVar2;
    fVar6 = (float)lift_icall((void *)(*(long *)*puVar5 + 0xd0), (long *)*puVar5);
    fVar7 = (float)lift_icall((void *)(*(long *)*puVar5 + 0xe0), *puVar5);
    fVar8 = (float)lift_icall((void *)(*(long *)*puVar5 + 0xe0), *puVar5);
    fVar9 = (float)lift_icall((void *)(*(long *)puVar5[8] + 0xe0), puVar5[8]);
    fVar10 = *(float *)(((unsigned char *)self) + 0x2c);
    fVar11 = *(float *)(((unsigned char *)self) + 0x24);
    lVar3 = lift_icall((void *)(*(long *)puVar5[8] + 0x158), puVar5[8]);
    if (*(float *)(lVar3 + 4) <= ABS(fVar11 - (fVar11 + fVar10 * 0.5))) {
      fVar9 = (fVar8 - fVar9) - fVar12;
      fVar8 = 1.0;
      if (0.0 <= fVar9) {
        fVar8 = fVar9;
      }
      lift_icall((void *)(*plVar4 + 0x480), plVar4,*(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24));
      lift_icall((void *)(*plVar4 + 0x90), 0x3f800000,fVar8 / local_8c,plVar4);
      fStack_94 = fVar7 - fVar12;
                    /* try { // try from 004ba8a8 to 004ba8b3 has its CatchHandler @ 004ba968 */
      local_98 = fVar6;
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_98);
      goto switchD_004ba48c_default;
    }
LAB_004ba73c:
    lift_icall((void *)(*plVar4 + 0x480), plVar4,0);
  default:
    goto switchD_004ba48c_default;
  }
  lift_icall((void *)(lVar3 + 0x90), fVar9 / local_90,fVar8,plVar4);
switchD_004ba48c_default:
  lift_icall((void *)(*plVar4 + 0x138), plVar4,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
  if (*(long *)(lVar1 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_windowUpdate4Line(0x3ba418UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, PARTS_DATA *, int)>(&CommonDialogWindowBase_windowUpdate4Line));
