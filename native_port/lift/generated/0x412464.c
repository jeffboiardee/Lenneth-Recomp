#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_ucvtf(...);
// particleDraw @ 0x412464

/* ss_SsEffectRenderV2_particleDraw(SsEffectEmitter*, double, SsEffectEmitter*,
   particleDrawData*) */

void __thiscall
ss_SsEffectRenderV2_particleDraw(SsEffectRenderV2 *self,SsEffectEmitter *param_1,double param_2,SsEffectEmitter *param_3,
          particleDrawData *param_4)

{
  long lVar1;
  long lVar2;
  long lVar3;
  int iVar4;
  long lVar5;
  ulong uVar6;
  float local_e0;
  float fStack_dc;
  float local_d8;
  float fStack_d4;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined4 local_b0;
  undefined8 local_ac;
  int local_a0;
  undefined4 local_9c;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  uint local_80;
  undefined8 local_7c;
  
  if (param_1 != (SsEffectEmitter *)0x0) {
    lVar2 = *(long *)(((unsigned char *)param_1) + 0x1a8);
    lVar3 = *(long *)(((unsigned char *)param_1) + 0x1b0);
    if (param_3 == (SsEffectEmitter *)0x0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *(int *)param_4;
    }
    SsEffectEmitter_updateEmitter(param_1,param_2,iVar4);
    if (0 < (int)((ulong)(lVar3 - lVar2) >> 2)) {
      lVar5 = 0;
      uVar6 = 0;
      do {
        lVar1 = *(long *)(((unsigned char *)param_1) + 0x1c0) + lVar5;
        if (*(int *)(lVar1 + 0xc) != 0) {
          local_90 = 0;
          local_88 = 0;
          local_80 = 0xffffffff;
          local_7c = 0;
          uStack_c8 = 0;
          local_d0 = 0;
          uStack_b8 = 0;
          local_c0 = 0;
          local_b0 = 0xffffffff;
          local_ac = 0;
          local_a0 = (int)uVar6 + *(int *)(lVar1 + 4);
          local_9c = 0;
          iVar4 = (int)*(undefined8 *)(lVar1 + 0x10);
          local_98 = CONCAT44((int)*(undefined8 *)(lVar1 + 0x18),iVar4);
          if (param_3 != (SsEffectEmitter *)0x0) {
            local_9c = *(undefined4 *)param_4;
          }
          if (*(int *)(*(long *)(((unsigned char *)param_1) + 0x1c0) + lVar5 + 8) != 0) {
            if (param_3 != (SsEffectEmitter *)0x0) {
              uStack_c8 = *(undefined8 *)(((unsigned char *)param_4) + 8);
              local_d0 = *(undefined8 *)param_4;
              SsEffectEmitter_updateParticle(param_3,(float)((int)uStack_c8 + iVar4),(particleDrawData *)&local_d0,false
                        );
              *(undefined8 *)(((unsigned char *)param_1) + 0x1e0) = local_c0;
            }
            SsEffectEmitter_updateParticle(param_1,(float)(param_2 + 0.0),(particleDrawData *)&local_a0,false);
            fStack_d4 = (float)NEON_ucvtf(local_80 >> 0x18);
            local_e0 = (float)NEON_ucvtf(local_80 & 0xff);
            fStack_dc = (float)NEON_ucvtf(local_80 >> 8 & 0xff);
            local_d8 = (float)NEON_ucvtf(local_80 >> 0x10 & 0xff);
            fStack_d4 = fStack_d4 / 255.0;
            local_e0 = local_e0 / 255.0;
            fStack_dc = fStack_dc / 255.0;
            local_d8 = local_d8 / 255.0;
            ss_SsEffectRenderV2_drawSprite(local_90 & 0xffffffff,(*(uint32_t *)((char *)&local_90 + 4)),(undefined4)local_7c,(*(uint32_t *)((char *)&local_7c + 4)),
                       (undefined4)local_88,(*(uint32_t *)((char *)&local_88 + 4)),self,((unsigned char *)param_1) + 8,&local_e0);
          }
        }
        uVar6 = uVar6 + 1;
        lVar5 = lVar5 + 0x20;
      } while (((ulong)(lVar3 - lVar2) >> 2 & 0xffffffff) != uVar6);
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_particleDraw(0x312464UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, SsEffectEmitter *, double, SsEffectEmitter *, particleDrawData *)>(&ss_SsEffectRenderV2_particleDraw));
