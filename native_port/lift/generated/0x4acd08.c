#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BUTTON_DATA @ 0x4acd08

/* WindowManager_BUTTON_DATA_BUTTON_DATA() */

void __thiscall WindowManager_BUTTON_DATA_BUTTON_DATA(BUTTON_DATA *self)

{
  *(undefined8 *)self = 0;
  *(undefined2 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x14) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x24) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x34) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x2c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x3c) = 0;
  return;
}


static lift_fn_register lift_reg_WindowManager_BUTTON_DATA_BUTTON_DATA(0x3acd08UL, (void *)static_cast<void (*)(BUTTON_DATA *)>(&WindowManager_BUTTON_DATA_BUTTON_DATA));
