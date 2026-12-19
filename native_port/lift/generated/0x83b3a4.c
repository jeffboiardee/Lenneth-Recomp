#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Data @ 0x83b3a4

/* cocos2d_Data_Data() */

void __thiscall cocos2d_Data_Data(Data *self)

{
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Data_Data(0x73b3a4UL, (void *)static_cast<void (*)(Data *)>(&cocos2d_Data_Data));
