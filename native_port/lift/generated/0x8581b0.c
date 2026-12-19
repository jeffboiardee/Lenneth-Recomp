#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x8581b0

/* cocos2d_Value_Value(char const*) */

void __thiscall cocos2d_Value_Value__0x8581b0(Value *self,char *param_1)

{
  lift_string *this_00;
  size_t sVar1;
  
  *(undefined4 *)(((unsigned char *)self) + 8) = 7;
  this_00 = (lift_string *)(lift_new(0x18));
  if (this_00 !=
      (lift_string *)0x0) {
    *(undefined8 *)this_00 = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 8) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
  }
  *(lift_string **)self = this_00
  ;
  if (param_1 != (char *)0x0) {
    sVar1 = strlen(param_1);
    lift_string_assign(this_00,param_1,sVar1);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Value_Value__0x8581b0(0x7581b0UL, reinterpret_cast<void *>(&cocos2d_Value_Value__0x8581b0));
