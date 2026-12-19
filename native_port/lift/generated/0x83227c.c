#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator= @ 0x83227c

/* cocos2d_Size_TEMPNAMEPLACEHOLDERVALUE(cocos2d::Size const&) */

void __thiscall lift_assign_blob(Size *self,Size *param_1)

{
  *(undefined8 *)self = *(undefined8 *)param_1;
  return;
}


