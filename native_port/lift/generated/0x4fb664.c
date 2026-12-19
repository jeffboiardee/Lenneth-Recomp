#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTable @ 0x4fb664

/* MessageAccess_setTable(SCEHEADER const*, MessageTable const*) */

void __thiscall
MessageAccess_setTable(MessageAccess *self,SCEHEADER *param_1,MessageTable *param_2)

{
  if (param_2 == (MessageTable *)0x0) {
    *(SCEHEADER **)(((unsigned char *)self) + 0x18) = param_1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x1;
    return;
  }
  *(MessageTable **)(((unsigned char *)self) + 0x18) = param_2;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x0;
  return;
}


static lift_fn_register lift_reg_MessageAccess_setTable(0x3fb664UL, (void *)static_cast<void (*)(MessageAccess *, SCEHEADER *, MessageTable *)>(&MessageAccess_setTable));
