#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIgnoreAnchorPointForPosition @ 0x816598

/* cocos2d_Sprite_setIgnoreAnchorPointForPosition(bool) */

void __thiscall cocos2d_Sprite_setIgnoreAnchorPointForPosition(Sprite *self,bool param_1)

{
  cocos2d_Node_setIgnoreAnchorPointForPosition((Node *)self,param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setIgnoreAnchorPointForPosition(0x716598UL, (void *)static_cast<void (*)(Sprite *, bool)>(&cocos2d_Sprite_setIgnoreAnchorPointForPosition));
