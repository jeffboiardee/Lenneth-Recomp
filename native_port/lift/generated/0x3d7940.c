#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// call_zseek64 @ 0x3d7940

void lift_c_cocos2d_call_zseek64__0x3d7940(zlib_filefunc64_32_def_s *param_1,void *param_2,ulonglong param_3,int param_4);
void lift_c_cocos2d_call_zseek64__0x3d7940(zlib_filefunc64_32_def_s *param_1,void *param_2,ulonglong param_3,int param_4)

{
  lift_icall((void *)&PTR_call_zseek64_00bbf530, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_call_zseek64__0x3d7940(0x2d7940UL, reinterpret_cast<void *>(&lift_c_cocos2d_call_zseek64__0x3d7940));
