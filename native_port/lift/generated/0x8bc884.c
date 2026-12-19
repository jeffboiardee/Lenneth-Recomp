#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// calculateMaxItems @ 0x8bc884

/* cocos2d_AtlasNode_calculateMaxItems() */

void __thiscall cocos2d_AtlasNode_calculateMaxItems(AtlasNode *self)

{
  long lVar1;
  Texture2D *pTVar2;
  Size *pSVar3;
  undefined8 uVar4;
  alignas(8) unsigned char local_30[0x8];
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  pTVar2 = (Texture2D *)cocos2d_TextureAtlas_getTexture(*(TextureAtlas **)(((unsigned char *)self) + 0x2e0));
  cocos2d_Texture2D_getContentSize(pTVar2);
  if (((unsigned char *)self)[0x304] != (unsigned char)0x0) {
    pTVar2 = (Texture2D *)cocos2d_TextureAtlas_getTexture(*(TextureAtlas **)(((unsigned char *)self) + 0x2e0));
    pSVar3 = (Size *)cocos2d_Texture2D_getContentSizeInPixels(pTVar2);
    lift_assign_blob((Size *)local_30,pSVar3);
  }
  uVar4 = (decltype(uVar4))NEON_scvtf(*(undefined8 *)(((unsigned char *)self) + 0x2d0),4);
  *(ulong *)(((unsigned char *)self) + 0x2c8) =
       CONCAT44((int)((*(uint32_t *)((char *)&local_30 + 4)) / lift_f32hi((uint64_t)(uVar4))),
                (int)((*(uint32_t *)((char *)&local_30 + 0)) / lift_f32lo((uint64_t)(uVar4))));
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_AtlasNode_calculateMaxItems(0x7bc884UL, (void *)static_cast<void (*)(AtlasNode *)>(&cocos2d_AtlasNode_calculateMaxItems));
