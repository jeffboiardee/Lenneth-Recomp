#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBatchNode @ 0x816be4

/* cocos2d_Sprite_getBatchNode() const */

undefined8 __thiscall cocos2d_Sprite_getBatchNode(Sprite *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x2d8);
}


static lift_fn_register lift_reg_cocos2d_Sprite_getBatchNode(0x716be4UL, (void *)static_cast<undefined8 (*)(Sprite *)>(&cocos2d_Sprite_getBatchNode));
