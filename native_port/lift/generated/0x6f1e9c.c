#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// run @ 0x6f1e9c

/* lift_c_cocos2d_Application_run() */

int __thiscall cocos2d_Application_run(Application *self) LIFT_C_LABEL("cocos2d_Application_run");
/* lift_c_cocos2d_Application_run() */

int __thiscall cocos2d_Application_run(Application *self)

{
  uint uVar1;
  
  uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x10), self);
  return -(uVar1 & 1);
}

static lift_fn_register lift_reg_cocos2d_Application_run_5f1e9c(0x5f1e9cUL, (void *)static_cast<int (*)(Application *)>(&cocos2d_Application_run));
