#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CGAffineToGL @ 0x8355d4

/* cocos2d_CGAffineToGL(cocos2d::AffineTransform const&, float*) */

void cocos2d_CGAffineToGL(AffineTransform *param_1,float *param_2)

{
  param_2[0xe] = 0.0;
  param_2[0xf] = 1.0;
  param_2[2] = 0.0;
  param_2[3] = 0.0;
  param_2[6] = 0.0;
  param_2[7] = 0.0;
  param_2[8] = 0.0;
  param_2[9] = 0.0;
  param_2[10] = 1.0;
  param_2[0xb] = 0.0;
  *param_2 = *(float *)param_1;
  param_2[4] = *(float *)(((unsigned char *)param_1) + 8);
  param_2[0xc] = *(float *)(((unsigned char *)param_1) + 0x10);
  param_2[1] = *(float *)(((unsigned char *)param_1) + 4);
  param_2[5] = *(float *)(((unsigned char *)param_1) + 0xc);
  param_2[0xd] = *(float *)(((unsigned char *)param_1) + 0x14);
  return;
}


static lift_fn_register lift_reg_cocos2d_CGAffineToGL(0x7355d4UL, (void *)static_cast<void (*)(AffineTransform *, float *)>(&cocos2d_CGAffineToGL));
