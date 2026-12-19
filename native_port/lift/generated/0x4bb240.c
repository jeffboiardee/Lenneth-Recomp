#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLineFunc @ 0x4bb240

/* CommonDialogTextDisp_addLineFunc(char const*, float, float, unsigned int, float, unsigned int,
   int, int) */

void __thiscall
CommonDialogTextDisp_addLineFunc(CommonDialogTextDisp *self,char *param_1,float param_2,float param_3,uint param_4,
          float param_5,uint param_6,int param_7,int param_8)

{
  undefined4 uVar1;
  undefined8 *puVar2;
  long lVar3;
  FLabel *this_00;
  undefined4 uVar4;
  undefined8 *puVar5;
  long lVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined8 local_88;
  undefined8 uStack_80;
  long local_78;
  
  lVar3 = tpidr_el0;
  local_78 = *(long *)(lVar3 + 0x28);
  lVar6 = *(long *)(((unsigned char *)self) + 8);
  fVar9 = *(float *)(lVar6 + 0x20);
  fVar8 = *(float *)(lVar6 + 0x24) + param_3;
  fVar7 = *(float *)(lVar6 + 0x34) * 0.5;
  if (fVar8 <= fVar7) {
    fVar7 = -fVar7;
    if (fVar8 < fVar7) {
      fVar7 = fVar7 - fVar8;
      *(float *)(((unsigned char *)self) + 0x44) = fVar7;
      if (fVar7 < 0.0) {
        *(float *)(((unsigned char *)self) + 0x44) = -fVar7;
      }
    }
  }
  else {
    *(float *)(((unsigned char *)self) + 0x40) = fVar8 - *(float *)(lVar6 + 0x34);
  }
  this_00 = (FLabel *)(lift_new(0x90));
                    /* try { // try from 004bb2f8 to 004bb30f has its CatchHandler @ 004bb3d8 */
  FLabel_FLabel(this_00,*(Node **)(*(long *)(lVar6 + 8) + 0x10),fVar9 + param_2,fVar8,0xfffff,
                 (int)param_5,true,false,param_1);
  local_88 = 0;
  uStack_80 = 0;
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  if ((void *)puVar2 < *(undefined8 **)(((unsigned char *)self) + 0x20)) {
    puVar5 = (undefined8 *)(puVar2 + 2);
    puVar2[1] = (undefined8)(0);
    *puVar2 = (undefined8)(0);
    *(undefined8 **)(((unsigned char *)self) + 0x18) = puVar5;
  }
  else {
    lift_vector_push_back<CommonDialogTextDisp::LINE_INFO>((void
                *)(((unsigned char *)self) + 0x10),(LINE_INFO *)&local_88);
    puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x18));
  }
  puVar5[-2] = (undefined8)(this_00);
  uVar4 = 7;
  if (param_7 == 1) {
    uVar4 = 1;
  }
  uVar1 = 4;
  if (param_7 != 0) {
    uVar1 = uVar4;
  }
  *(int *)(*(long *)(((unsigned char *)self) + 0x18) + -8) = param_8;
  FLabel_setDrawType(this_00,uVar1);
  FLabel_setColor(this_00,param_6 >> 0x18,param_6 >> 0x10 & 0xff,param_6 >> 8 & 0xff);
  FLabel_setAlpha(this_00,param_6 & 0xff);
  FLabel_setVisible(this_00,*(bool *)(*(long *)(((unsigned char *)self) + 8) + 0x48));
  if (*(long *)(lVar3 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_addLineFunc(0x3bb240UL, (void *)static_cast<void (*)(CommonDialogTextDisp *, char *, float, float, uint, float, uint, int, int)>(&CommonDialogTextDisp_addLineFunc));
