#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTable @ 0x4fb658

/* MessageAccess_setTable(MessageTable const*) */

void __thiscall MessageAccess_setTable(MessageAccess *self,MessageTable *param_1)

{
  *(MessageTable **)(((unsigned char *)self) + 0x18) = param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x0;
  return;
}


static lift_fn_register lift_reg_MessageAccess_setTable(0x3fb658UL, (void *)static_cast<void (*)(MessageAccess *, MessageTable *)>(&MessageAccess_setTable));
