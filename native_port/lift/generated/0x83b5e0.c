#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBytes @ 0x83b5e0

/* lift_c_cocos2d_Data_getBytes() const */

undefined8 __thiscall cocos2d_Data_getBytes(Data *self) LIFT_C_LABEL("cocos2d_Data_getBytes");
/* lift_c_cocos2d_Data_getBytes() const */

undefined8 __thiscall cocos2d_Data_getBytes(Data *self)

{
  return *(undefined8 *)self;
}

static lift_fn_register lift_reg_cocos2d_Data_getBytes_73b5e0(0x73b5e0UL, (void *)static_cast<undefined8 (*)(Data *)>(&cocos2d_Data_getBytes));
