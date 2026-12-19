#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeAllChildrenWithCleanup @ 0x815dec

/* cocos2d_Sprite_removeAllChildrenWithCleanup(bool) */

void __thiscall cocos2d_Sprite_removeAllChildrenWithCleanup(Sprite *self,bool param_1)

{
  long *plVar1;
  long *plVar2;
  undefined *puVar3;
  undefined *puVar4;
  long lVar5;
  Sprite *pSVar6;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_typeinfo_00bc3de8, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_typeinfo_00bc3d48, 0, 8);
  if (*(long *)(((unsigned char *)self) + 0x2d8) != 0) {
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x160));
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x168));
    if (plVar1 != plVar2) {
      lVar5 = *plVar1;
      while( true ) {
        if ((lVar5 != 0) &&
           (pSVar6 = (Sprite *)lift_dynamic_cast(lVar5,puVar3,puVar4,0), pSVar6 != (Sprite *)0x0)) {
          cocos2d_SpriteBatchNode_removeSpriteFromAtlas(*(SpriteBatchNode **)(((unsigned char *)self) + 0x2d8),pSVar6);
        }
        plVar1 = (long *)(plVar1 + 1);
        if (plVar2 == plVar1) break;
        lVar5 = *plVar1;
      }
    }
  }
  cocos2d_Node_removeAllChildrenWithCleanup((Node *)self,param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_removeAllChildrenWithCleanup(0x715decUL, (void *)static_cast<void (*)(Sprite *, bool)>(&cocos2d_Sprite_removeAllChildrenWithCleanup));
