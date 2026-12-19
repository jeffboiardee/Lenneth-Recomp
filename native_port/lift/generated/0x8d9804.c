#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
using zlib_filefunc64_def_s = zlib_filefunc64_32_def_s;
// fill_fopen64_filefunc @ 0x8d9804

/* lift_c_cocos2d_fill_fopen64_filefunc(cocos2d::zlib_filefunc64_def_s*) */

void cocos2d_fill_fopen64_filefunc(zlib_filefunc64_def_s *param_1) LIFT_C_LABEL("cocos2d_fill_fopen64_filefunc");
/* lift_c_cocos2d_fill_fopen64_filefunc(cocos2d::zlib_filefunc64_def_s*) */

void cocos2d_fill_fopen64_filefunc(zlib_filefunc64_def_s *param_1)

{
  *(undefined1 **)param_1 = lift_code_addr(LAB_008d9864);
  *(undefined1 **)(((unsigned char *)param_1) + 0x18) = lift_code_addr(LAB_008d98bc);
  *(undefined1 **)(((unsigned char *)param_1) + 0x20) = lift_code_addr(LAB_008d98c4);
  *(undefined1 **)(((unsigned char *)param_1) + 0x10) = lift_code_addr(LAB_008d979c);
  *(undefined1 **)(((unsigned char *)param_1) + 8) = lift_code_addr(LAB_008d9784);
  *(undefined1 **)(((unsigned char *)param_1) + 0x30) = lift_code_addr(LAB_008d97fc);
  *(undefined1 **)(((unsigned char *)param_1) + 0x28) = lift_code_addr(LAB_008d97f4);
  *(undefined8 *)(((unsigned char *)param_1) + 0x38) = 0;
  return;
}

static lift_fn_register lift_reg_cocos2d_fill_fopen64_filefunc_7d9804(0x7d9804UL, (void *)static_cast<void (*)(zlib_filefunc64_def_s *)>(&cocos2d_fill_fopen64_filefunc));
