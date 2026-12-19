#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// call_ztell64 @ 0x3d24e0

void lift_c_cocos2d_call_ztell64__0x3d24e0(zlib_filefunc64_32_def_s *param_1,void *param_2);
void lift_c_cocos2d_call_ztell64__0x3d24e0(zlib_filefunc64_32_def_s *param_1,void *param_2)

{
  lift_icall((void *)&PTR_call_ztell64_00bbcb00, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_call_ztell64__0x3d24e0(0x2d24e0UL, reinterpret_cast<void *>(&lift_c_cocos2d_call_ztell64__0x3d24e0));
