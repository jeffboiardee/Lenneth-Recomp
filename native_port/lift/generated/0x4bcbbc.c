#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButtonOne @ 0x4bcbbc

/* CommonDialog_addButtonOne(char const*, int, float, float, int, bool) */

void __thiscall
CommonDialog_addButtonOne(CommonDialog *self,char *param_1,int param_2,float param_3,float param_4,int param_5,
          bool param_6)

{
  CommonDialogButtons_addButtonOne((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),param_1,param_2,param_3,param_4,param_5,param_6);
  return;
}


static lift_fn_register lift_reg_CommonDialog_addButtonOne(0x3bcbbcUL, (void *)static_cast<void (*)(CommonDialog *, char *, int, float, float, int, bool)>(&CommonDialog_addButtonOne));
