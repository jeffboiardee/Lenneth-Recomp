#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
struct _JavaVM;
// setJavaVM @ 0x3c4500

void cocos2d_JniHelper_setJavaVM__0x3c4500(_JavaVM *param_1)

{
  lift_icall((void *)&PTR_setJavaVM_00bb5b10, param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_JniHelper_setJavaVM__0x3c4500(0x2c4500UL, reinterpret_cast<void *>(&cocos2d_JniHelper_setJavaVM__0x3c4500));
