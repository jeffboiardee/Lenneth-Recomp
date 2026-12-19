#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c89c @ 0x98c89c

void FUN_0098c89c(long *param_1) LIFT_C_LABEL("FUN_0098c89c");
void FUN_0098c89c(long *param_1)

{
  lift_icall((void *)(*param_1 + 0x10), (void *)param_1);
  jpeg_destroy(param_1);
                    /* WARNING: Subroutine does not return */
  exit(1);
}


static lift_fn_register lift_reg_FUN_0098c89c(0x88c89cUL, (void *)static_cast<void (*)(long *)>(&FUN_0098c89c));
