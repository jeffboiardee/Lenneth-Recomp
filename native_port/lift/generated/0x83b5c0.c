#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isNull @ 0x83b5c0

/* cocos2d_Data_isNull() const */

bool __thiscall cocos2d_Data_isNull(Data *self)

{
  if (*(long *)self == 0) {
    return true;
  }
  return *(long *)(((unsigned char *)self) + 8) == 0;
}


static lift_fn_register lift_reg_cocos2d_Data_isNull(0x73b5c0UL, (void *)static_cast<bool (*)(Data *)>(&cocos2d_Data_isNull));
