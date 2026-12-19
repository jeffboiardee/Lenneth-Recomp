#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c6ac @ 0x98c6ac

void FUN_0098c6ac(long *param_1,int param_2) LIFT_C_LABEL("FUN_0098c6ac");
void FUN_0098c6ac(long *param_1,int param_2)

{
  long lVar1;
  long lVar2;
  
  lVar2 = *param_1;
  if (param_2 < 0) {
    lVar1 = *(long *)(lVar2 + 0x80);
    if ((lVar1 == 0) || (2 < *(int *)(lVar2 + 0x7c))) {
      lift_icall((void *)(lVar2 + 0x10), param_1);
      lVar1 = *(long *)(lVar2 + 0x80);
    }
    *(long *)(lVar2 + 0x80) = lVar1 + 1;
    return;
  }
  if (*(int *)(lVar2 + 0x7c) < param_2) {
    return;
  }
  lift_icall((void *)(lVar2 + 0x10));
  return;
}


static lift_fn_register lift_reg_FUN_0098c6ac(0x88c6acUL, (void *)static_cast<void (*)(long *, int)>(&FUN_0098c6ac));
