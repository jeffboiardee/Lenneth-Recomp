#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x4151f8

/* ss_FuncParticleElementBasic_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementBasic_initializeParticle(FuncParticleElementBasic *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  undefined8 uVar7;
  int iVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float local_58;
  float fStack_54;
  
  uVar1 = *(undefined4 *)(((unsigned char *)param_2) + 8);
  uVar2 = *(undefined4 *)(((unsigned char *)param_2) + 0xc);
  *(undefined4 *)(((unsigned char *)param_3) + 0xb0) = 0xffffffff;
  uVar7 = (decltype(uVar7))NEON_fmov(0x3f800000,4);
  *(undefined4 *)(((unsigned char *)param_3) + 0x78) = uVar1;
  *(undefined4 *)(((unsigned char *)param_3) + 0x7c) = uVar2;
  *(undefined8 *)(((unsigned char *)param_3) + 0x90) = uVar7;
  *(undefined8 *)(((unsigned char *)param_3) + 0xa8) = 0xffffffffffffffff;
  *(undefined4 *)(((unsigned char *)param_3) + 0x68) = uVar1;
  *(undefined4 *)(((unsigned char *)param_3) + 0x6c) = uVar2;
  *(undefined8 *)(((unsigned char *)param_3) + 0x70) = *(undefined8 *)(((unsigned char *)param_3) + 0x78);
  iVar4 = *(int *)(((unsigned char *)param_1) + 0x20);
  iVar8 = *(int *)(((unsigned char *)param_1) + 0x24);
  uVar3 = (decltype(uVar3))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  *(float *)(((unsigned char *)param_3) + 0x34) =
       ((float)iVar8 - (float)iVar4) * ((float)(uVar3 >> 9 | 0x3f800000) + -1.0) + (float)iVar4;
  *(float *)(((unsigned char *)param_3) + 0x3c) = (float)*(int *)(((unsigned char *)param_1) + 0x34);
  fVar5 = *(float *)(((unsigned char *)param_1) + 0x28);
  fVar9 = *(float *)(((unsigned char *)param_1) + 0x2c);
  uVar3 = (decltype(uVar3))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  fVar6 = (float)(uVar3 >> 9 | 0x3f800000) + -1.0;
  fVar10 = *(float *)(((unsigned char *)param_1) + 0x14);
  fVar11 = *(float *)(((unsigned char *)param_1) + 0x18);
  uVar3 = (decltype(uVar3))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  fVar10 = fVar10 + (fVar11 - fVar10) * ((float)(uVar3 >> 9 | 0x3f800000) + -1.0);
  *(float *)(((unsigned char *)param_3) + 0xb4) = fVar10;
  *(float *)(((unsigned char *)param_3) + 0xb8) = fVar10;
  sincosf((fVar5 + 0.0 + (fVar9 * 0.5 * (fVar6 + fVar6) - fVar9 * 0.5) + 90.0) * 0.017453292,
          &fStack_54,&local_58);
  *(undefined8 *)(((unsigned char *)param_3) + 200) = 0;
  *(undefined4 *)(((unsigned char *)param_3) + 0xe0) = 0;
  ((unsigned char *)param_3)[0xe4] = (unsigned char)0x0;
  *(float *)(((unsigned char *)param_3) + 0xc0) = local_58;
  *(float *)(((unsigned char *)param_3) + 0xc4) = fStack_54;
  *(undefined8 *)(((unsigned char *)param_3) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)param_3) + 0x88) = 0;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementBasic_initializeParticle(0x3151f8UL, (void *)static_cast<void (*)(FuncParticleElementBasic *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementBasic_initializeParticle));
