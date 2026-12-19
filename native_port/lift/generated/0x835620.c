#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GLToCGAffine @ 0x835620

/* cocos2d_GLToCGAffine(float const*, cocos2d::AffineTransform*) */

void cocos2d_GLToCGAffine(float *param_1,AffineTransform *param_2)

{
  *(float *)param_2 = *param_1;
  *(float *)(((unsigned char *)param_2) + 8) = param_1[4];
  *(float *)(((unsigned char *)param_2) + 0x10) = param_1[0xc];
  *(float *)(((unsigned char *)param_2) + 4) = param_1[1];
  *(float *)(((unsigned char *)param_2) + 0xc) = param_1[5];
  *(float *)(((unsigned char *)param_2) + 0x14) = param_1[0xd];
  return;
}


static lift_fn_register lift_reg_cocos2d_GLToCGAffine(0x735620UL, (void *)static_cast<void (*)(float *, AffineTransform *)>(&cocos2d_GLToCGAffine));
