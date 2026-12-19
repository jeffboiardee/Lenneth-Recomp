#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4b9c98

/* CommonDialogWindowBase_update() */

unsigned long __thiscall CommonDialogWindowBase_update__0x4b9c98(CommonDialogWindowBase *self)

{
  int iVar1;
  alignas(8) unsigned char CVar2[0x2f0];
  long lVar3;
  undefined4 uVar4;
  long lVar5;
  long lVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  float fVar9;
  float fVar10;
  undefined8 local_40;
  long local_38;
  
  lVar3 = tpidr_el0;
  local_38 = *(long *)(lVar3 + 0x28);
  uVar4 = *(undefined4 *)self;
  switch(uVar4) {
  case 0:
    goto switchD_004b9ce0_caseD_0;
  case 1:
    iVar1 = *(int *)(((unsigned char *)self) + 0x40) + 1;
    fVar9 = (float)iVar1 / (float)*(int *)(((unsigned char *)self) + 0x3c);
    *(int *)(((unsigned char *)self) + 0x40) = iVar1;
    *(float *)(((unsigned char *)self) + 0x28) = *(float *)(((unsigned char *)self) + 0x30) * fVar9;
    *(float *)(((unsigned char *)self) + 0x2c) =
         *(float *)(((unsigned char *)self) + 0x38) + fVar9 * (*(float *)(((unsigned char *)self) + 0x34) - *(float *)(((unsigned char *)self) + 0x38));
    if (*(int *)(((unsigned char *)self) + 0x3c) <= iVar1) {
      uVar4 = 2;
      *(float *)(((unsigned char *)self) + 0x28) = *(float *)(((unsigned char *)self) + 0x30);
      *(float *)(((unsigned char *)self) + 0x2c) = *(float *)(((unsigned char *)self) + 0x34);
      *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
      goto LAB_004b9f10;
    }
    uVar4 = 1;
  default:
    lift_store(&CVar2, (uint64_t)(((unsigned char *)self)[0x48]));
joined_r0x004b9d84:
    if (lift_load(&CVar2, 0, 1) != (unsigned char)0x0) {
LAB_004b9f1c:
      puVar7 = (undefined8 *)**(undefined8 **)(((unsigned char *)self) + 8);
      uVar8 = (decltype(uVar8))NEON_rev64(CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x2c))) * 0.5,
                                  lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x2c)) * 0.5),4);
      fVar10 = lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x20));
      fVar9 = lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x20))) + lift_f32hi((uint64_t)(uVar8));
      lift_icall((void *)(*(long *)*puVar7 + 0x480), CONCAT44(fVar9,fVar10 + lift_f32lo((uint64_t)(uVar8))),(long *)*puVar7,0xff);
      uVar8 = (decltype(uVar8))NEON_scvtf(CONCAT44((int)fVar9,(int)(fVar10 - lift_f32lo((uint64_t)(uVar8)))),4);
                    /* try { // try from 004b9f74 to 004b9f7b has its CatchHandler @ 004ba100 */
      local_40 = uVar8;
      lift_icall((void *)(*(long *)*puVar7 + 0x98), (long *)*puVar7,&local_40);
      fVar9 = ABS(*(float *)(((unsigned char *)self) + 0x24) - lift_f32hi((uint64_t)(uVar8)));
      lVar5 = lift_icall((void *)(*(long *)*puVar7 + 0x158), *puVar7);
      if (*(float *)(lVar5 + 4) <= fVar9) {
        lVar6 = *(long *)*puVar7;
        fVar9 = 1.0;
      }
      else {
        lVar6 = *(long *)*puVar7;
        fVar9 = fVar9 / *(float *)(lVar5 + 4);
      }
      lift_icall((void *)(lVar6 + 0x90), 0x3f800000,fVar9);
      CommonDialogWindowBase_windowUpdateCorner(self,(PARTS_DATA *)(puVar7 + 4),1,0xff,
                         (int)(*(float *)(((unsigned char *)self) + 0x20) + *(float *)(((unsigned char *)self) + 0x30) * 0.5),
                         (int)(*(float *)(((unsigned char *)self) + 0x24) + *(float *)(((unsigned char *)self) + 0x2c) * 0.5));
      CommonDialogWindowBase_windowUpdateCorner(self,(PARTS_DATA *)(puVar7 + 8),2,0xff,
                         (int)(*(float *)(((unsigned char *)self) + 0x20) - *(float *)(((unsigned char *)self) + 0x30) * 0.5),
                         (int)(*(float *)(((unsigned char *)self) + 0x24) - *(float *)(((unsigned char *)self) + 0x2c) * 0.5));
      CommonDialogWindowBase_windowUpdateCorner(self,(PARTS_DATA *)(puVar7 + 0xc),3,0xff,
                         (int)(*(float *)(((unsigned char *)self) + 0x20) + *(float *)(((unsigned char *)self) + 0x30) * 0.5),
                         (int)(*(float *)(((unsigned char *)self) + 0x24) - *(float *)(((unsigned char *)self) + 0x2c) * 0.5));
      CommonDialogWindowBase_windowUpdate4Line(self,(PARTS_DATA *)(puVar7 + 0x10),4);
      CommonDialogWindowBase_windowUpdate4Line(self,(PARTS_DATA *)(puVar7 + 0x14),5);
      CommonDialogWindowBase_windowUpdate4Line(self,(PARTS_DATA *)(puVar7 + 0x18),6);
      CommonDialogWindowBase_windowUpdate4Line(self,(PARTS_DATA *)(puVar7 + 0x1c),7);
      CommonDialogWindowBase_windowUpdateInner(self);
LAB_004ba0b8:
      uVar4 = *(undefined4 *)self;
    }
switchD_004b9ce0_caseD_0:
    if (*(long *)(lVar3 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
      __stack_chk_fail();
    }
    return uVar4;
  case 2:
    uVar4 = 3;
LAB_004b9f10:
    *(undefined4 *)self = uVar4;
    if (((unsigned char *)self)[0x48] == (unsigned char)0x0) goto switchD_004b9ce0_caseD_0;
    goto LAB_004b9f1c;
  case 4:
    iVar1 = *(int *)(((unsigned char *)self) + 0x40) + 1;
    fVar9 = 1.0 - (float)iVar1 / (float)*(int *)(((unsigned char *)self) + 0x3c);
    *(int *)(((unsigned char *)self) + 0x40) = iVar1;
    *(float *)(((unsigned char *)self) + 0x28) = *(float *)(((unsigned char *)self) + 0x30) * fVar9;
    *(float *)(((unsigned char *)self) + 0x2c) =
         *(float *)(((unsigned char *)self) + 0x38) + fVar9 * (*(float *)(((unsigned char *)self) + 0x34) - *(float *)(((unsigned char *)self) + 0x38));
    if (*(int *)(((unsigned char *)self) + 0x3c) <= iVar1) {
      uVar8 = (decltype(uVar8))NEON_fmov(0x3f800000,4);
      uVar4 = 5;
      *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x28) = uVar8;
      *(undefined4 *)self = 5;
      goto switchD_004b9ce0_caseD_0;
    }
    uVar4 = 4;
    lift_store(&CVar2, (uint64_t)(((unsigned char *)self)[0x48]));
    goto joined_r0x004b9d84;
  case 5:
    *(undefined4 *)self = 0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x49) = 0x1;
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0x18) = 0;
    lift_icall((void *)(**(long **)**(undefined8 **)(((unsigned char *)self) + 8) + 0x160), *(long **)**(undefined8 **)(((unsigned char *)self) + 8),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0x38) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0x20) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0x20),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0x58) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0x40) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0x40),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0x78) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0x60) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0x60),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0x98) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0x80) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0x80),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0xb8) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0xa0) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0xa0),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0xd8) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0xc0) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0xc0),0);
    *(undefined1 *)(**(long **)(((unsigned char *)self) + 8) + 0xf8) = 0;
    lift_icall((void *)(**(long **)(**(long **)(((unsigned char *)self) + 8) + 0xe0) + 0x160), *(long **)(**(long **)(((unsigned char *)self) + 8) + 0xe0),0);
    *(undefined1 *)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 0x18) = 0;
    lift_icall((void *)(*(long *)**(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8) + 0x160), (long *)**(undefined8 **)(*(long *)(((unsigned char *)self) + 8) + 8),0);
    goto LAB_004ba0b8;
  }
}


static lift_fn_register lift_reg_CommonDialogWindowBase_update(0x3b9c98UL, (void *)static_cast<unsigned long (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_update__0x4b9c98));
