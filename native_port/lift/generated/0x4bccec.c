#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// add3LienButtonForTestBattle @ 0x4bccec

/* CommonDialog_add3LienButtonForTestBattle(int, int, int, int) */

void __thiscall
CommonDialog_add3LienButtonForTestBattle(CommonDialog *self,int param_1,int param_2,int param_3,int param_4)

{
  CommonDialogButtons *this_00;
  undefined *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_partyTrainingStrTbl2_type_00bc2be0, 0, 8);
  fVar2 = *(float *)(((unsigned char *)self) + 0x20);
  fVar3 = *(float *)(((unsigned char *)self) + 0x24);
  fVar4 = *(float *)(((unsigned char *)self) + 0x30);
  fVar5 = *(float *)(((unsigned char *)self) + 0x34);
  this_00 = (CommonDialogButtons *)(((unsigned char *)self) + 0x1a0);
  CommonDialogButtons_addButtonOne(this_00,*(char **)lift_load(&PTR_partyTrainingStrTbl2_type_00bc2be0, 0, 8),param_2,fVar2,
             fVar3 + fVar5 * 0.1,10,false);
  CommonDialogButtons_addButtonOne(this_00,*(char **)(puVar1 + 8),param_3,fVar2,fVar3 + fVar5,10,false);
  CommonDialogButtons_addButtonOne(this_00,*(char **)(puVar1 + 0x10),param_4,fVar2,fVar3 - fVar5 * 0.1,10,false);
  CommonDialogButtons_addButtonOne(this_00,"CLOSE",param_1,fVar2 + fVar4 * 0.5,fVar3 - fVar5 * 0.5,10,false);
  return;
}


static lift_fn_register lift_reg_CommonDialog_add3LienButtonForTestBattle(0x3bccecUL, (void *)static_cast<void (*)(CommonDialog *, int, int, int, int)>(&CommonDialog_add3LienButtonForTestBattle));
