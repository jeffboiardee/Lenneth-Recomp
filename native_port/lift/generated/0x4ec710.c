#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// copyFrameBufferTextureToTexture @ 0x4ec710

/* xpLibgpu_copyFrameBufferTextureToTexture(unsigned int, float, float, float, float, float, float,
   float, float) */

void xpLibgpu_copyFrameBufferTextureToTexture(uint param_1,float param_2,float param_3,float param_4,float param_5,float param_6,
               float param_7,float param_8,float param_9)

{
  float fVar1;
  float fVar2;
  
  fVar1 = (float)NEON_ucvtf(**(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8));
  fVar2 = (float)NEON_ucvtf((*(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8))[1]);
  copyFrameBufferTextureToTexture
            (param_1,param_2,param_3,param_4,param_5,fVar1,fVar2,param_6,param_7,param_8,param_9,
             fVar1,fVar2);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_copyFrameBufferTextureToTexture(0x3ec710UL, (void *)static_cast<void (*)(uint, float, float, float, float, float, float, float, float)>(&xpLibgpu_copyFrameBufferTextureToTexture));
