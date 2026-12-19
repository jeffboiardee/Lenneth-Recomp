#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MessageAccess @ 0x4fb5c8

/* MessageAccess_MessageAccess() */

void __thiscall MessageAccess_MessageAccess(MessageAccess *self)

{
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0x3a03126f;
  *(undefined2 *)(((unsigned char *)self) + 0x24) = 0x900;
  return;
}


static lift_fn_register lift_reg_MessageAccess_MessageAccess(0x3fb5c8UL, (void *)static_cast<void (*)(MessageAccess *)>(&MessageAccess_MessageAccess));
