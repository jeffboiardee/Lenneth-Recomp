#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// call_zseek64 @ 0x8d963c

/* lift_c_cocos2d_call_zseek64(cocos2d::zlib_filefunc64_32_def_s const*, void*, unsigned long long, int)
    */

void cocos2d_call_zseek64(zlib_filefunc64_32_def_s *param_1,void *param_2,ulonglong param_3,int param_4) LIFT_C_LABEL("cocos2d_call_zseek64");
/* lift_c_cocos2d_call_zseek64(cocos2d::zlib_filefunc64_32_def_s const*, void*, unsigned long long, int)
    */

void cocos2d_call_zseek64(zlib_filefunc64_32_def_s *param_1,void *param_2,ulonglong param_3,int param_4)

{
  if (*(void **)(((unsigned char *)param_1) + 0x20) == (void *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x008d9654. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lift_icall((void *)(((unsigned char *)param_1) + 0x50), *(undefined8 *)(((unsigned char *)param_1) + 0x38),param_2,param_3,param_4);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x008d9648. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(((unsigned char *)param_1) + 0x20), *(undefined8 *)(((unsigned char *)param_1) + 0x38));
  return;
}

static lift_fn_register lift_reg_cocos2d_call_zseek64_7d963c(0x7d963cUL, (void *)static_cast<void (*)(zlib_filefunc64_32_def_s *, void *, ulonglong, int)>(&cocos2d_call_zseek64));
