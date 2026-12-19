#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// show @ 0x4afc84

/* WindowManager_WindowFace_show(int, int, int, int, int, int) */

void __thiscall
WindowManager_WindowFace_show(WindowFace *self,int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  long lVar1;
  undefined *puVar2;
  long *plVar3;
  float *pfVar4;
  long lVar5;
  int iVar6;
  CVPDataBase *this_00;
  float fVar7;
  float fVar8;
  float fVar9;
  float local_80;
  float fStack_7c;
  long local_78;
  
  lVar1 = tpidr_el0;
  local_78 = *(long *)(lVar1 + 0x28);
  plVar3 = (long *)(*(long **)self);
  if (plVar3 != (long *)0x0) {
    iVar6 = *(int *)(((unsigned char *)self) + 8);
    if (iVar6 < 0xff) {
      iVar6 = iVar6 + param_6;
      *(int *)(((unsigned char *)self) + 8) = iVar6;
      if (iVar6 < 0x100) {
        if (iVar6 < 0) {
          iVar6 = 0;
          *(undefined4 *)(((unsigned char *)self) + 8) = 0;
        }
      }
      else {
        iVar6 = 0xff;
        *(undefined4 *)(((unsigned char *)self) + 8) = 0xff;
      }
    }
    lift_icall((void *)(*plVar3 + 0x480), plVar3,iVar6);
    fVar9 = (float)param_4 * 1.025;
    pfVar4 = (float *)lift_icall((void *)(**(long **)((unsigned char *)self) + 0x158), *(long **)((unsigned char *)self));
    fVar7 = *pfVar4;
    lVar5 = lift_icall((void *)(**(long **)((unsigned char *)self) + 0x158), *(long **)self);
    plVar3 = (long *)(*(long **)self);
    fVar8 = *(float *)(lVar5 + 4);
    if (param_5 == 1) {
      lift_icall((void *)(*plVar3 + 0x138), plVar3,lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8));
      cocos2d_Sprite_setFlippedX(*(Sprite **)self,true);
    }
    else {
      lift_icall((void *)(*plVar3 + 0x138), plVar3,lift_load(&PTR_ANCHOR_BOTTOM_RIGHT_00bbff28, 0, 8));
    }
    lift_icall((void *)(**(long **)((unsigned char *)self) + 0x90), ((float)param_3 * 1.025) / fVar7,fVar9 / fVar8);
    plVar3 = (long *)(*(long **)self);
    if (plVar3 != (long *)0x0) {
      local_80 = (float)param_1;
      fStack_7c = 719.0 - (float)((int)(((float)param_4 - fVar9) + (float)param_2) + 5);
                    /* try { // try from 004afe00 to 004afe07 has its CatchHandler @ 004afe94 */
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_80);
    }
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
    this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (this_00 == (CVPDataBase *)0x0) {
      this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004afe24 to 004afe27 has its CatchHandler @ 004afe80 */
      CVPDataBase_CVPDataBase(this_00);
      *(CVPDataBase **)puVar2 = this_00;
    }
    lift_icall((void *)(**(long **)((unsigned char *)self) + 0x160), *(long **)self,*(int *)(((unsigned char *)this_00) + 0x14) != 0);
  }
  if (*(long *)(lVar1 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WindowFace_show(0x3afc84UL, (void *)static_cast<void (*)(WindowFace *, int, int, int, int, int, int)>(&WindowManager_WindowFace_show));
