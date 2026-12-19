#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addChild @ 0x815bc0

/* cocos2d_Sprite_addChild(cocos2d::Node*, int, int) */

void __thiscall cocos2d_Sprite_addChild(Sprite *self,Node *param_1,int param_2,int param_3)

{
  Sprite *pSVar1;
  long lVar2;
  
  if (param_1 == (Node *)0x0) {
    return;
  }
  if (*(long *)(((unsigned char *)self) + 0x2d8) != 0) {
    pSVar1 = (Sprite *)lift_dynamic_cast(param_1,lift_load(&PTR_typeinfo_00bc3d48, 0, 8),lift_load(&PTR_typeinfo_00bc3de8, 0, 8),0);
    if (pSVar1 == (Sprite *)0x0) {
      return;
    }
    lVar2 = lift_icall((void *)(*(long *)((unsigned char *)pSVar1) + 0x538), pSVar1);
    if (lVar2 == 0) {
      return;
    }
    cocos2d_SpriteBatchNode_appendChild(*(SpriteBatchNode **)(((unsigned char *)self) + 0x2d8),pSVar1);
    if (((unsigned char *)self)[0x1e3] == (unsigned char)0x0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x608), self);
    }
  }
  cocos2d_Node_addChild((Node *)self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_addChild(0x715bc0UL, (void *)static_cast<void (*)(Sprite *, Node *, int, int)>(&cocos2d_Sprite_addChild));
