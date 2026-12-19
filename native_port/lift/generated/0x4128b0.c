#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x4128b0

/* ss_SsEffectRenderV2_draw() */

void __thiscall ss_SsEffectRenderV2_draw(SsEffectRenderV2 *self)

{
  long lVar1;
  long lVar2;
  int iVar3;
  SsEffectEmitter *pSVar4;
  long *plVar5;
  long *plVar6;
  ulong uVar7;
  long lVar8;
  SsEffectEmitter *pSVar9;
  long lVar10;
  long lVar11;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined8 local_78;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 local_58;
  
  if (0.0 <= *(float *)(((unsigned char *)self) + 0x58)) {
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x30));
    if (plVar6 != plVar5) {
      uVar7 = 0;
      lVar8 = *plVar5;
      while( true ) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x188) = *(undefined4 *)(((unsigned char *)self) + 0x84);
          plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
          plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x30));
        }
        uVar7 = uVar7 + 1;
        if ((ulong)((long)plVar6 - (long)plVar5 >> 3) <= uVar7) break;
        lVar8 = plVar5[uVar7];
      }
      if (plVar6 != plVar5) {
        uVar7 = 0;
        do {
          pSVar9 = (SsEffectEmitter *)plVar5[uVar7];
          if (*(SsEffectEmitter **)(((unsigned char *)pSVar9) + 0x1e8) == (SsEffectEmitter *)0x0) {
            ss_SsEffectRenderV2_particleDraw(self,pSVar9,(double)*(float *)(((unsigned char *)self) + 0x5c),(SsEffectEmitter *)0x0,
                         (particleDrawData *)0x0);
          }
          else {
            SsEffectEmitter_updateEmitter(*(SsEffectEmitter **)(((unsigned char *)pSVar9) + 0x1e8),(double)*(float *)(((unsigned char *)self) + 0x5c),0);
            pSVar4 = (SsEffectEmitter *)(*(SsEffectEmitter **)(((unsigned char *)pSVar9) + 0x1e8));
            lVar8 = *(long *)(((unsigned char *)pSVar4) + 0x1a8);
            lVar2 = *(long *)(((unsigned char *)pSVar4) + 0x1b0);
            if (0 < (int)((ulong)(lVar2 - lVar8) >> 2)) {
              lVar10 = 0;
              lVar11 = 0;
              while( true ) {
                lVar1 = *(long *)(((unsigned char *)pSVar4) + 0x1c0) + lVar10;
                if (*(int *)(lVar1 + 0xc) != 0) {
                  local_60 = 0xffffffff;
                  uStack_5c = 0;
                  local_58 = 0;
                  local_80 = (undefined4)lVar11;
                  uStack_7c = 0;
                  iVar3 = (int)*(undefined8 *)(lVar1 + 0x10);
                  local_78 = CONCAT44((int)*(undefined8 *)(lVar1 + 0x18),iVar3);
                  ss_SsEffectRenderV2_particleDraw(self,pSVar9,(double)((*(float *)(((unsigned char *)self) + 0x5c) + 0.0) - (float)iVar3),
                               pSVar4,(particleDrawData *)&local_80);
                }
                if (((ulong)(lVar2 - lVar8) >> 2 & 0xffffffff) - 1 == lVar11) break;
                pSVar4 = (SsEffectEmitter *)(*(SsEffectEmitter **)(((unsigned char *)pSVar9) + 0x1e8));
                lVar11 = lVar11 + 1;
                lVar10 = lVar10 + 0x20;
              }
            }
          }
          plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
          uVar7 = uVar7 + 1;
        } while (uVar7 < (ulong)(*(long *)(((unsigned char *)self) + 0x30) - (long)plVar5 >> 3));
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_draw(0x3128b0UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_draw));
