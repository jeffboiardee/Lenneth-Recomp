#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// handleTouchesMove @ 0x82de70

/* cocos2d_GLView_handleTouchesMove(int, long*, float*, float*) */

void cocos2d_GLView_handleTouchesMove(int param_1,long *param_2,float *param_3,float *param_4)

{
                    /* WARNING: Could not recover jumptable at 0x0082de80. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)(ulong)(uint)param_1 + 0xf0));
  return;
}


static lift_fn_register lift_reg_cocos2d_GLView_handleTouchesMove(0x72de70UL, (void *)static_cast<void (*)(int, long *, float *, float *)>(&cocos2d_GLView_handleTouchesMove));
