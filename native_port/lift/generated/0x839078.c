#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getValue @ 0x839078

/* cocos2d_Configuration_getValue(lift_string const&, cocos2d::Value const&) const */

Value * __thiscall
cocos2d_Configuration_getValue(Configuration *self,void *param_1,Value *param_2)

{
  long lVar1;
  
  lVar1 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::Value>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Value>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Value>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Value>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x40),param_1);
  if (lVar1 != 0) {
    lVar1 = std::
            __hash_table<std::__hash_value_type<lift_string,cocos2d::Value>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Value>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Value>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Value>>>
            ::
            find<lift_string>
                      ((void
                        *)(((unsigned char *)self) + 0x40),param_1);
    if (lVar1 == 0) {
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("unordered_map::at: key not found");
    }
    param_2 = (Value *)(lVar1 + 0x28);
  }
  return param_2;
}


static lift_fn_register lift_reg_cocos2d_Configuration_getValue(0x739078UL, (void *)static_cast<Value * (*)(Configuration *, void *, Value *)>(&cocos2d_Configuration_getValue));
