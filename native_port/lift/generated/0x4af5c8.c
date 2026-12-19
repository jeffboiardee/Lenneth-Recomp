#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// WindowManager @ 0x4af5c8

/* WindowManager_WindowManager() */

void __thiscall WindowManager_WindowManager(WindowManager *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0;
  return;
}


static lift_fn_register lift_reg_WindowManager_WindowManager(0x3af5c8UL, (void *)static_cast<void (*)(WindowManager *)>(&WindowManager_WindowManager));
