#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeChild @ 0x815da4

/* cocos2d_Sprite_removeChild(cocos2d::Node*, bool) */

void __thiscall cocos2d_Sprite_removeChild(Sprite *self,Node *param_1,bool param_2)

{
  if (*(SpriteBatchNode **)(((unsigned char *)self) + 0x2d8) != (SpriteBatchNode *)0x0) {
    cocos2d_SpriteBatchNode_removeSpriteFromAtlas(*(SpriteBatchNode **)(((unsigned char *)self) + 0x2d8),(Sprite *)param_1);
  }
  cocos2d_Node_removeChild((Node *)self,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_removeChild(0x715da4UL, (void *)static_cast<void (*)(Sprite *, Node *, bool)>(&cocos2d_Sprite_removeChild));
