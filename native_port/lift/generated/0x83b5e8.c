#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSize @ 0x83b5e8

/* lift_c_cocos2d_Data_getSize() const */

undefined8 __thiscall cocos2d_Data_getSize(Data *self) LIFT_C_LABEL("cocos2d_Data_getSize");
/* lift_c_cocos2d_Data_getSize() const */

undefined8 __thiscall cocos2d_Data_getSize(Data *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 8);
}

static lift_fn_register lift_reg_cocos2d_Data_getSize_73b5e8(0x73b5e8UL, (void *)static_cast<undefined8 (*)(Data *)>(&cocos2d_Data_getSize));
