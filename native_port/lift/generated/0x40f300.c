#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// genarate @ 0x40f300

/* ss_SsEffectRenderEmitter_genarate(SsEffectRenderer*) */

undefined8 __thiscall
ss_SsEffectRenderEmitter_genarate(SsEffectRenderEmitter *self,SsEffectRenderer *param_1)

{
  uint uVar1;
  long *plVar2;
  ulong uVar3;
  int iVar4;
  uint uVar5;
  float fVar6;
  
  if ((((unsigned char *)self)[0x100] != (unsigned char)0x0) && (((unsigned char *)self)[0x30] != (unsigned char)0x0)) {
    uVar1 = *(uint *)(((unsigned char *)self) + 0xd8);
    if ((int)uVar1 < 2) {
      uVar1 = 1;
    }
    if (*(float *)(((unsigned char *)self) + 200) <= *(float *)(((unsigned char *)self) + 0xcc)) {
      iVar4 = *(int *)(((unsigned char *)self) + 0xf8);
      uVar5 = 0;
      do {
        do {
          if ((iVar4 < *(int *)(((unsigned char *)self) + 0xc0)) &&
             (*(SsEffectNode **)(((unsigned char *)self) + 0xb0) != (SsEffectNode *)0x0)) {
            plVar2 = (long *)SsEffectRenderer_CreateAtom(param_1,0,(SsEffectRenderAtom *)self,
                                        *(SsEffectNode **)(((unsigned char *)self) + 0xb0));
            if (plVar2 == (long *)0x0) {
              return 0;
            }
            lift_icall((void *)(*plVar2 + 0x10), (void *)plVar2);
            lift_icall((void *)(*plVar2 + 0x20), *(undefined4 *)(((unsigned char *)param_1) + 0x137a84),plVar2);
            uVar3 = lift_icall((void *)(*plVar2 + 0x18), plVar2,param_1);
            if ((uVar3 & 1) == 0) {
              return 0;
            }
            iVar4 = iVar4 + 1;
          }
          uVar5 = uVar5 + 1;
        } while (uVar5 < uVar1);
        uVar5 = 0;
        fVar6 = *(float *)(((unsigned char *)self) + 0xcc) - *(float *)(((unsigned char *)self) + 200);
        *(float *)(((unsigned char *)self) + 0xcc) = fVar6;
      } while (*(float *)(((unsigned char *)self) + 200) <= fVar6);
    }
  }
  return 1;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_genarate(0x30f300UL, (void *)static_cast<undefined8 (*)(SsEffectRenderEmitter *, SsEffectRenderer *)>(&ss_SsEffectRenderEmitter_genarate));
