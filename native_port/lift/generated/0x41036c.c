#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reload @ 0x41036c

/* ss_SsEffectRenderer_reload() */

void __thiscall ss_SsEffectRenderer_reload(SsEffectRenderer *self)

{
  SsEffectRenderer *pSVar1;
  SsEffectRenderer *pSVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined *puVar5;
  SsEffectRenderAtom *pSVar6;
  SsEffectNode *pSVar7;
  long lVar8;
  
  ss_SsEffectRenderer_clearUpdateList(self);
  pSVar1 = (SsEffectRenderer *)(((unsigned char *)self) + 0x137a70);
  pSVar6 = (SsEffectRenderAtom *)(*(SsEffectRenderAtom **)pSVar1);
  if (pSVar6 == (SsEffectRenderAtom *)0x0) {
    pSVar6 = (SsEffectRenderAtom *)(lift_new(0x48));
    lVar8 = (decltype(lVar8))NEON_fmov(0x3f800000,4);
    *(undefined2 *)(((unsigned char *)pSVar6) + 0x30) = 1;
    *(long *)(((unsigned char *)pSVar6) + 0x18) = lVar8;
    uVar4 = (decltype(uVar4))lift_load(&DAT_009ca360, 0, 8);
    *(undefined4 *)(((unsigned char *)pSVar6) + 0x3c) = 0x3f800000;
    puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc2940, 0, 8);
    *(long *)(((unsigned char *)pSVar6) + 8) = 0;
    *(long *)(((unsigned char *)pSVar6) + 0x10) = 0;
    *(long *)(((unsigned char *)pSVar6) + 0x20) = 0;
    *(long *)(((unsigned char *)pSVar6) + 0x28) = 0;
    ((unsigned char *)pSVar6)[0x32] = (unsigned char)0x0;
    ((unsigned char *)pSVar6)[0x40] = (unsigned char)0x0;
    *(undefined4 *)(((unsigned char *)pSVar6) + 0x44) = 0;
    *(undefined **)pSVar6 = puVar5 + 0x10;
    *(undefined8 *)(((unsigned char *)pSVar6) + 0x34) = uVar4;
    *(SsEffectRenderAtom **)pSVar1 = pSVar6;
  }
  lVar8 = *(long *)(((unsigned char *)self) + 8);
  pSVar7 = (SsEffectNode *)(*(SsEffectNode **)(*(long *)(lVar8 + 8) + 0x10));
  pSVar2 = (SsEffectRenderer *)(((unsigned char *)self) + 0x14);
  if (*(char *)(lVar8 + 0x2c) != '\0') {
    pSVar2 = (SsEffectRenderer *)(lVar8 + 0x28);
  }
  if (pSVar7 != (SsEffectNode *)0x0) {
    uVar3 = *(uint *)pSVar2;
    while( true ) {
      ss_SsEffectRenderer_CreateAtom(self,uVar3,pSVar6,pSVar7);
      pSVar7 = (SsEffectNode *)(*(SsEffectNode **)(((unsigned char *)pSVar7) + 0x20));
      if (pSVar7 == (SsEffectNode *)0x0) break;
      pSVar6 = (SsEffectRenderAtom *)(*(SsEffectRenderAtom **)pSVar1);
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_reload(0x31036cUL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_reload));
