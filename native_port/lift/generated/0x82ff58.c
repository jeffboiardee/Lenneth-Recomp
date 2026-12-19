#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0082ff58 @ 0x82ff58

void FUN_0082ff58(long *param_1) LIFT_C_LABEL("FUN_0082ff58");
void FUN_0082ff58(long *param_1)

{
  long lVar1;
  undefined1 auStack_e8 [200];
  
  lVar1 = *param_1;
  lift_icall((void *)(lVar1 + 0x18), param_1,auStack_e8);
                    /* WARNING: Subroutine does not return */
  longjmp(*(jmp_buf *)(lVar1 + 0xa8),1);
}


static lift_fn_register lift_reg_FUN_0082ff58(0x72ff58UL, (void *)static_cast<void (*)(long *)>(&FUN_0082ff58));
