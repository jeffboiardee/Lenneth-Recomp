#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLittleLine3OkButtonLong @ 0x4be818

/* CommonDialog_createLittleLine3OkButtonLong(char const*, char const*, char const*, int) */

void __thiscall
CommonDialog_createLittleLine3OkButtonLong(CommonDialog *self,char *param_1,char *param_2,char *param_3,int param_4)

{
  undefined8 uVar1;
  
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar1 = (decltype(uVar1))lift_load(&DAT_009e8678, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar1;
  if (320.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  CommonDialog_addLittleWindowUILine3(self,param_1,param_2,param_3);
  CommonDialog_addCustomOkButton(self,param_4,640.0,463.0);
  *(int *)(((unsigned char *)self) + 0x254) = param_4;
  return;
}


static lift_fn_register lift_reg_CommonDialog_createLittleLine3OkButtonLong(0x3be818UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, char *, int)>(&CommonDialog_createLittleLine3OkButtonLong));
