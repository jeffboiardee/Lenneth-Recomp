#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// call_zopen64 @ 0x8d9620

/* lift_c_cocos2d_call_zopen64(cocos2d::zlib_filefunc64_32_def_s const*, void const*, int) */

void cocos2d_call_zopen64(zlib_filefunc64_32_def_s *param_1,void *param_2,int param_3) LIFT_C_LABEL("cocos2d_call_zopen64");
/* lift_c_cocos2d_call_zopen64(cocos2d::zlib_filefunc64_32_def_s const*, void const*, int) */

void cocos2d_call_zopen64(zlib_filefunc64_32_def_s *param_1,void *param_2,int param_3)

{
  if (*(void **)param_1 == (void *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x008d9638. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lift_icall((void *)(((unsigned char *)param_1) + 0x40), *(undefined8 *)(((unsigned char *)param_1) + 0x38),param_2,param_3);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x008d962c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(param_1), *(undefined8 *)(((unsigned char *)param_1) + 0x38));
  return;
}

static lift_fn_register lift_reg_cocos2d_call_zopen64_7d9620(0x7d9620UL, (void *)static_cast<void (*)(zlib_filefunc64_32_def_s *, void *, int)>(&cocos2d_call_zopen64));
