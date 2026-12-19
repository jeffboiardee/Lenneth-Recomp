#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x415884

/* ss_FuncParticleElementInitColor_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

FuncParticleElementInitColor * __thiscall
ss_FuncParticleElementInitColor_initializeParticle(FuncParticleElementInitColor *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  unsigned char SVar1;
  unsigned char SVar2;
  unsigned char SVar3;
  unsigned char SVar4;
  unsigned char SVar5;
  byte bVar6;
  char cVar7;
  unsigned char SVar8;
  unsigned char SVar9;
  unsigned char SVar10;
  unsigned char SVar11;
  
  SVar10 = ((unsigned char *)param_1)[0x10];
  SVar1 = ((unsigned char *)param_1)[0x14];
  SVar11 = ((unsigned char *)param_1)[0x11];
  SVar9 = ((unsigned char *)param_1)[0x12];
  SVar8 = ((unsigned char *)param_1)[0x13];
  SVar2 = ((unsigned char *)param_1)[0x15];
  SVar3 = ((unsigned char *)param_1)[0x16];
  SVar4 = ((unsigned char *)param_1)[0x17];
  SVar5 = SVar1;
  if ((byte)SVar1 <= (byte)SVar10) {
    SVar5 = SVar10;
    SVar10 = SVar1;
  }
  bVar6 = (char)SVar5 - (char)SVar10;
  if (bVar6 != 0) {
    self = (FuncParticleElementInitColor *)
           CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
    cVar7 = '\0';
    if (bVar6 != 0) {
      cVar7 = (char)((uint)self / (uint)bVar6);
    }
    SVar10 = (unsigned char)((char)SVar10 + ((char)self - cVar7 * bVar6));
  }
  SVar1 = SVar2;
  if ((byte)SVar2 <= (byte)SVar11) {
    SVar1 = SVar11;
    SVar11 = SVar2;
  }
  bVar6 = (char)SVar1 - (char)SVar11;
  *(unsigned char *)(((unsigned char *)param_3) + 0xac) = SVar10;
  if (bVar6 != 0) {
    self = (FuncParticleElementInitColor *)
           CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
    cVar7 = '\0';
    if (bVar6 != 0) {
      cVar7 = (char)((uint)self / (uint)bVar6);
    }
    SVar11 = (unsigned char)((char)SVar11 + ((char)self - cVar7 * bVar6));
  }
  SVar10 = SVar3;
  if ((byte)SVar3 <= (byte)SVar9) {
    SVar10 = SVar9;
    SVar9 = SVar3;
  }
  bVar6 = (char)SVar10 - (char)SVar9;
  *(unsigned char *)(((unsigned char *)param_3) + 0xad) = SVar11;
  if (bVar6 != 0) {
    self = (FuncParticleElementInitColor *)
           CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
    cVar7 = '\0';
    if (bVar6 != 0) {
      cVar7 = (char)((uint)self / (uint)bVar6);
    }
    SVar9 = (unsigned char)((char)SVar9 + ((char)self - cVar7 * bVar6));
  }
  SVar10 = SVar4;
  if ((byte)SVar4 <= (byte)SVar8) {
    SVar10 = SVar8;
    SVar8 = SVar4;
  }
  bVar6 = (char)SVar10 - (char)SVar8;
  *(unsigned char *)(((unsigned char *)param_3) + 0xae) = SVar9;
  if (bVar6 != 0) {
    self = (FuncParticleElementInitColor *)
           CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
    cVar7 = '\0';
    if (bVar6 != 0) {
      cVar7 = (char)((uint)self / (uint)bVar6);
    }
    SVar8 = (unsigned char)((char)SVar8 + ((char)self - cVar7 * bVar6));
  }
  *(unsigned char *)(((unsigned char *)param_3) + 0xaf) = SVar8;
  *(undefined4 *)(((unsigned char *)param_3) + 0xa8) = *(undefined4 *)(((unsigned char *)param_3) + 0xac);
  return self;
}


static lift_fn_register lift_reg_ss_FuncParticleElementInitColor_initializeParticle(0x315884UL, (void *)static_cast<FuncParticleElementInitColor * (*)(FuncParticleElementInitColor *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementInitColor_initializeParticle));
