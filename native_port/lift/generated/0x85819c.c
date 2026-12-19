#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x85819c

/* cocos2d_Value_Value(bool) */

void __thiscall cocos2d_Value_Value__0x85819c(Value *self,bool param_1)

{
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
  lift_value_set_scalar(self, (long)(param_1));
  return;
}
