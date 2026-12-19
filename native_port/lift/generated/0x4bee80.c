#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLittleLine1YesNoButton @ 0x4bee80

/* CommonDialog_createLittleLine1YesNoButton(char const*, int, int) */

void __thiscall
CommonDialog_createLittleLine1YesNoButton(CommonDialog *self,char *param_1,int param_2,int param_3)

{
  undefined8 uVar1;
  
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar1 = (decltype(uVar1))lift_load(&DAT_009e8670, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar1;
  if (320.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  CommonDialog_addLittleWindowUILine1(self,param_1);
  CommonDialog_addCustomYesButton(self,param_2,770.0,463.0);
  CommonDialog_addCustomNoButton(self,param_3,510.0,463.0);
  *(int *)(((unsigned char *)self) + 0x254) = param_3;
  return;
}


static lift_fn_register lift_reg_CommonDialog_createLittleLine1YesNoButton(0x3bee80UL, (void *)static_cast<void (*)(CommonDialog *, char *, int, int)>(&CommonDialog_createLittleLine1YesNoButton));
