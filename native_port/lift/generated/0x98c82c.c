#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c82c @ 0x98c82c

void FUN_0098c82c(long *param_1) LIFT_C_LABEL("FUN_0098c82c");
void FUN_0098c82c(long *param_1)

{
  undefined *puVar1;
  undefined1 auStack_d0 [200];
  long lStack_8;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR___stack_chk_guard_00bc13f8, 0, 8);
  lStack_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  lift_icall((void *)(*param_1 + 0x18), param_1,auStack_d0);
  fprintf((FILE *)((*(unsigned char **)&PTR___sF_00bc25d0) + 0x130),"%s\n",auStack_d0);
  if (lStack_8 != *(long *)puVar1) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098c82c(0x88c82cUL, (void *)static_cast<void (*)(long *)>(&FUN_0098c82c));
