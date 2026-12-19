#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPolygonInfo @ 0x816d64

/* cocos2d_Sprite_setPolygonInfo(cocos2d::PolygonInfo const&) */

void __thiscall cocos2d_Sprite_setPolygonInfo(Sprite *self,PolygonInfo *param_1)

{
  cocos2d_PolygonInfo_assign((PolygonInfo *)(((unsigned char *)self) + 0x468),param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setPolygonInfo(0x716d64UL, (void *)static_cast<void (*)(Sprite *, PolygonInfo *)>(&cocos2d_Sprite_setPolygonInfo));
