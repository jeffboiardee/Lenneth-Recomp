#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Data @ 0x83b3ac

/* cocos2d_Data_Data(cocos2d::Data&&) */

void __thiscall cocos2d_Data_Data(Data *self,Data *param_1)

{
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = *(undefined8 *)param_1;
  *(undefined8 *)(((unsigned char *)self) + 8) = *(undefined8 *)(((unsigned char *)param_1) + 8);
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)(((unsigned char *)param_1) + 8) = 0;
  return;
}

static lift_fn_register lift_reg_cocos2d_Data_Data_73b3ac(0x73b3acUL, (void *)static_cast<void (*)(Data *, Data *)>(&cocos2d_Data_Data));
