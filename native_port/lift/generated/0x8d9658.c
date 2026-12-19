#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// call_ztell64 @ 0x8d9658

/* lift_c_cocos2d_call_ztell64(cocos2d::zlib_filefunc64_32_def_s const*, void*) */

void cocos2d_call_ztell64(zlib_filefunc64_32_def_s *param_1,void *param_2) LIFT_C_LABEL("cocos2d_call_ztell64");
/* lift_c_cocos2d_call_ztell64(cocos2d::zlib_filefunc64_32_def_s const*, void*) */

void cocos2d_call_ztell64(zlib_filefunc64_32_def_s *param_1,void *param_2)

{
  if (*(long *)(((unsigned char *)param_1) + 0x20) == 0) {
                    /* WARNING: Could not recover jumptable at 0x008d9674. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lift_icall((void *)(((unsigned char *)param_1) + 0x48), *(undefined8 *)(((unsigned char *)param_1) + 0x38));
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x008d9668. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(((unsigned char *)param_1) + 0x18), *(undefined8 *)(((unsigned char *)param_1) + 0x38));
  return;
}

static lift_fn_register lift_reg_cocos2d_call_ztell64_7d9658(0x7d9658UL, (void *)static_cast<void (*)(zlib_filefunc64_32_def_s *, void *)>(&cocos2d_call_ztell64));
