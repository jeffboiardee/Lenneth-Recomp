#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGLDefaultValues @ 0x3bdd30

void __thiscall lift_c_cocos2d_Director_setGLDefaultValues__0x3bdd30(Director *self);
void __thiscall lift_c_cocos2d_Director_setGLDefaultValues__0x3bdd30(Director *self)

{
  lift_icall((void *)&PTR_setGLDefaultValues_00bb2728, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Director_setGLDefaultValues__0x3bdd30(0x2bdd30UL, reinterpret_cast<void *>(&lift_c_cocos2d_Director_setGLDefaultValues__0x3bdd30));
