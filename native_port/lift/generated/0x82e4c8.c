#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// renderScene @ 0x82e4c8

/* cocos2d_GLView_renderScene(cocos2d::Scene*, cocos2d::Renderer*) */

void __thiscall cocos2d_GLView_renderScene(GLView *self,Scene *param_1,Renderer *param_2)

{
                    /* WARNING: Could not recover jumptable at 0x0082e4e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x518), param_1,param_2,lift_load(&PTR_IDENTITY_00bc2df0, 0, 8),0);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLView_renderScene(0x72e4c8UL, (void *)static_cast<void (*)(GLView *, Scene *, Renderer *)>(&cocos2d_GLView_renderScene));
