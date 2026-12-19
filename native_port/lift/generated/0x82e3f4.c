#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// handleTouchesCancel @ 0x82e3f4

/* cocos2d_GLView_handleTouchesCancel(int, long*, float*, float*) */

void __thiscall
cocos2d_GLView_handleTouchesCancel(GLView *self,int param_1,long *param_2,float *param_3,float *param_4)

{
  cocos2d_GLView_handleTouchesOfEndOrCancel(self,3,param_1,param_2,param_3,param_4);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLView_handleTouchesCancel(0x72e3f4UL, (void *)static_cast<void (*)(GLView *, int, long *, float *, float *)>(&cocos2d_GLView_handleTouchesCancel));
