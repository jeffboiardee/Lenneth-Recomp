#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MessageAccess @ 0x4fb5e8

/* MessageAccess_MessageAccess(MessageAccess const&) */

void __thiscall MessageAccess_MessageAccess(MessageAccess *self,MessageAccess *param_1)

{
  *(undefined8 *)self = *(undefined8 *)param_1;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
  *(undefined4 *)(((unsigned char *)self) + 0x20) = *(undefined4 *)(((unsigned char *)param_1) + 0x20);
  ((unsigned char *)self)[0x24] = ((unsigned char *)param_1)[0x24];
  ((unsigned char *)self)[0x25] = ((unsigned char *)param_1)[0x25];
  return;
}


static lift_fn_register lift_reg_MessageAccess_MessageAccess(0x3fb5e8UL, (void *)static_cast<void (*)(MessageAccess *, MessageAccess *)>(&MessageAccess_MessageAccess));
