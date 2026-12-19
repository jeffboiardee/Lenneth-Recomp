#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x4159bc

/* ss_FuncParticleElementInitColor_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*)
    */

void __thiscall
ss_FuncParticleElementInitColor_initalizeEffect(FuncParticleElementInitColor *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  unsigned char SVar1;
  unsigned char SVar2;
  unsigned char SVar3;
  unsigned char SVar4;
  unsigned char SVar5;
  unsigned char SVar6;
  unsigned char SVar7;
  unsigned char SVar8;
  unsigned char SVar9;
  
  ((unsigned char *)param_2)[0x104] = (unsigned char)0x1;
  SVar1 = ((unsigned char *)param_1)[0x13];
  SVar2 = ((unsigned char *)param_1)[0x17];
  SVar3 = ((unsigned char *)param_1)[0x10];
  SVar4 = ((unsigned char *)param_1)[0x14];
  SVar5 = ((unsigned char *)param_1)[0x11];
  SVar6 = ((unsigned char *)param_1)[0x15];
  SVar7 = ((unsigned char *)param_1)[0x12];
  SVar8 = ((unsigned char *)param_1)[0x16];
  SVar9 = SVar2;
  if ((byte)SVar2 <= (byte)SVar1) {
    SVar9 = SVar1;
    SVar1 = SVar2;
  }
  SVar2 = SVar4;
  if ((byte)SVar4 <= (byte)SVar3) {
    SVar2 = SVar3;
    SVar3 = SVar4;
  }
  ((unsigned char *)param_2)[0x10c] = (unsigned char)((char)SVar9 - (char)SVar1);
  SVar4 = SVar6;
  if ((byte)SVar6 <= (byte)SVar5) {
    SVar4 = SVar5;
    SVar5 = SVar6;
  }
  ((unsigned char *)param_2)[0x109] = (unsigned char)((char)SVar2 - (char)SVar3);
  SVar2 = SVar8;
  if ((byte)SVar8 <= (byte)SVar7) {
    SVar2 = SVar7;
    SVar7 = SVar8;
  }
  ((unsigned char *)param_2)[0x10a] = (unsigned char)((char)SVar4 - (char)SVar5);
  *(unsigned char *)(((unsigned char *)param_2) + 0x108) = SVar1;
  *(unsigned char *)(((unsigned char *)param_2) + 0x105) = SVar3;
  *(unsigned char *)(((unsigned char *)param_2) + 0x106) = SVar5;
  *(unsigned char *)(((unsigned char *)param_2) + 0x107) = SVar7;
  ((unsigned char *)param_2)[0x10b] = (unsigned char)((char)SVar2 - (char)SVar7);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementInitColor_initalizeEffect(0x3159bcUL, (void *)static_cast<void (*)(FuncParticleElementInitColor *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementInitColor_initalizeEffect));
