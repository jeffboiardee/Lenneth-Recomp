#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// call_zopen64 @ 0x3bf080

void lift_c_cocos2d_call_zopen64__0x3bf080(zlib_filefunc64_32_def_s *param_1,void *param_2,int param_3);
void lift_c_cocos2d_call_zopen64__0x3bf080(zlib_filefunc64_32_def_s *param_1,void *param_2,int param_3)

{
  lift_icall((void *)&PTR_call_zopen64_00bb30d0, param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_call_zopen64__0x3bf080(0x2bf080UL, reinterpret_cast<void *>(&lift_c_cocos2d_call_zopen64__0x3bf080));
