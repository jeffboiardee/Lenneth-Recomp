#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x415e94

/* ss_FuncParticleElementTransSize_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementTransSize_initializeParticle(FuncParticleElementTransSize *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  float fVar10;
  float fVar11;
  
  fVar4 = *(float *)(((unsigned char *)param_1) + 0x10);
  fVar5 = *(float *)(((unsigned char *)param_1) + 0x14);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  fVar6 = *(float *)(((unsigned char *)param_1) + 0x20);
  fVar7 = *(float *)(((unsigned char *)param_1) + 0x1c);
  uVar2 = (decltype(uVar2))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  uVar8 = (decltype(uVar8))NEON_fmov(0x3f800000,4);
  uVar9 = (decltype(uVar9))NEON_fmov(0xbf800000,4);
  fVar10 = *(float *)(((unsigned char *)param_1) + 0x28);
  fVar11 = *(float *)(((unsigned char *)param_1) + 0x2c);
  uVar3 = (decltype(uVar3))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  fVar10 = fVar10 + (fVar11 - fVar10) * ((float)(uVar3 >> 9 | 0x3f800000) + -1.0);
  *(ulong *)(((unsigned char *)param_3) + 0xa0) =
       CONCAT44(((fVar7 + (fVar6 - fVar7) *
                          ((float)CONCAT13((char)((ulong)uVar8 >> 0x38),
                                           CONCAT12((byte)(uVar2 >> 0x19) |
                                                    (byte)((ulong)uVar8 >> 0x30),
                                                    CONCAT11((byte)(uVar2 >> 0x11) |
                                                             (byte)((ulong)uVar8 >> 0x28),
                                                             (byte)(uVar2 >> 9) |
                                                             (byte)((ulong)uVar8 >> 0x20)))) +
                          lift_f32hi((uint64_t)(uVar9)))) * fVar10 -
                lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_3) + 0x98)))) /
                *(float *)(((unsigned char *)param_3) + 0x34),
                ((fVar4 + (fVar5 - fVar4) *
                          ((float)CONCAT13((char)((ulong)uVar8 >> 0x18),
                                           CONCAT12((byte)(uVar1 >> 0x19) |
                                                    (byte)((ulong)uVar8 >> 0x10),
                                                    CONCAT11((byte)(uVar1 >> 0x11) |
                                                             (byte)((ulong)uVar8 >> 8),
                                                             (byte)(uVar1 >> 9) | (byte)uVar8))) +
                          lift_f32lo((uint64_t)(uVar9)))) * fVar10 - lift_f32lo(*(undefined8 *)(((unsigned char *)param_3) + 0x98))) /
                *(float *)(((unsigned char *)param_3) + 0x34));
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTransSize_initializeParticle(0x315e94UL, (void *)static_cast<void (*)(FuncParticleElementTransSize *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementTransSize_initializeParticle));
