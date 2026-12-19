#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
using zlib_filefunc64_def_s = zlib_filefunc64_32_def_s;
// fill_fopen64_filefunc @ 0x3c6880

void lift_c_cocos2d_fill_fopen64_filefunc__0x3c6880(zlib_filefunc64_def_s *param_1);
void lift_c_cocos2d_fill_fopen64_filefunc__0x3c6880(zlib_filefunc64_def_s *param_1)

{
  lift_icall((void *)&PTR_fill_fopen64_filefunc_00bb6cd0, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_fill_fopen64_filefunc__0x3c6880(0x2c6880UL, reinterpret_cast<void *>(&lift_c_cocos2d_fill_fopen64_filefunc__0x3c6880));
