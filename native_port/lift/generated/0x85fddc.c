#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color3B @ 0x85fddc

/* cocos2d_Color3B_Color3B() */

void __thiscall cocos2d_Color3B_Color3B__0x85fddc(Color3B *self)

{
  *(undefined2 *)self = 0;
  ((unsigned char *)self)[2] = (unsigned char)0x0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Color3B_Color3B__0x85fddc(0x75fddcUL, reinterpret_cast<void *>(&cocos2d_Color3B_Color3B__0x85fddc));
