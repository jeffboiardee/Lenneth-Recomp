#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPolygonInfo @ 0x816d5c

/* cocos2d_Sprite_getPolygonInfo() const */

Sprite * __thiscall cocos2d_Sprite_getPolygonInfo(Sprite *self)

{
  return (Sprite *)(((unsigned char *)self) + 0x468);
}


static lift_fn_register lift_reg_cocos2d_Sprite_getPolygonInfo(0x716d5cUL, (void *)static_cast<Sprite * (*)(Sprite *)>(&cocos2d_Sprite_getPolygonInfo));
