#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLineAuto @ 0x4bafb4

/* CommonDialogTextDisp_addLineAuto(char const* const*, float, float, unsigned int, float, unsigned
   int, int) */

void __thiscall
CommonDialogTextDisp_addLineAuto(CommonDialogTextDisp *self,char **param_1,float param_2,float param_3,uint param_4,
          float param_5,uint param_6,int param_7)

{
  uint uVar1;
  ulong uVar2;
  undefined4 in_register_00005004;
  undefined4 in_register_00005024;
  undefined4 in_register_00005044;
  
  uVar2 = 0;
  do {
    if (param_1[uVar2] == (char *)0x0) {
      uVar1 = (uint)uVar2;
      goto joined_r0x004bb00c;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 != 0x20);
  do {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x10), CONCAT44(in_register_00005004,param_2),CONCAT44(in_register_00005024,param_3),
               CONCAT44(in_register_00005044,param_5),self,*param_1,param_4,param_6,param_7,
               0xffffffff);
    uVar1 = (int)uVar2 - 1;
    uVar2 = (ulong)uVar1;
    param_1 = param_1 + 1;
joined_r0x004bb00c:
  } while (uVar1 != 0);
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_addLineAuto(0x3bafb4UL, (void *)static_cast<void (*)(CommonDialogTextDisp *, char **, float, float, uint, float, uint, int)>(&CommonDialogTextDisp_addLineAuto));
