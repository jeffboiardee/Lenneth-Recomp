#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x85815c

/* cocos2d_Value_Value(int) */

void __thiscall cocos2d_Value_Value(Value *self,int param_1)

{
  *(undefined4 *)(((unsigned char *)self) + 8) = 2;
  *(int *)self = param_1;
  return;
}


