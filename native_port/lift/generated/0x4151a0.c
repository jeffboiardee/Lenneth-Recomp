#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEmmiter @ 0x4151a0

/* ss_FuncParticleElementBasic_initalizeEmmiter(SsEffectElementBase*,
   SsEffectRenderEmitter*) */

void __thiscall
ss_FuncParticleElementBasic_initalizeEmmiter(FuncParticleElementBasic *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  *(undefined4 *)(((unsigned char *)param_2) + 0xc0) = *(undefined4 *)(((unsigned char *)param_1) + 0xc);
  *(float *)(((unsigned char *)param_2) + 200) = (float)*(int *)(((unsigned char *)param_1) + 0x30);
  iVar1 = *(int *)(((unsigned char *)param_1) + 0x34);
  *(float *)(((unsigned char *)param_2) + 0x34) = (float)iVar1;
  *(float *)(((unsigned char *)param_2) + 0x3c) = (float)*(int *)(((unsigned char *)param_1) + 0x34);
  uVar2 = *(undefined4 *)(((unsigned char *)param_1) + 0x38);
  ((unsigned char *)param_2)[0x40] = (unsigned char)0x0;
  *(undefined4 *)(((unsigned char *)param_2) + 0xd8) = uVar2;
  *(undefined4 *)(((unsigned char *)param_2) + 0x104) = *(undefined4 *)(((unsigned char *)param_1) + 0x3c);
  if (iVar1 == 0) {
    ((unsigned char *)param_2)[0x40] = (unsigned char)0x1;
    return;
  }
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementBasic_initalizeEmmiter(0x3151a0UL, (void *)static_cast<void (*)(FuncParticleElementBasic *, SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_FuncParticleElementBasic_initalizeEmmiter));
