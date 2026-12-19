#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update_lazyResult @ 0x4bcb48

/* CommonDialog_update_lazyResult() */

undefined4 __thiscall CommonDialog_update_lazyResult(CommonDialog *self)

{
  undefined4 uVar1;
  
  CommonDialog_update(self);
  if (**(int **)(((unsigned char *)self) + 600) == 5) {
    uVar1 = *(undefined4 *)(((unsigned char *)self) + 0x248);
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


static lift_fn_register lift_reg_CommonDialog_update_lazyResult(0x3bcb48UL, (void *)static_cast<undefined4 (*)(CommonDialog *)>(&CommonDialog_update_lazyResult));
