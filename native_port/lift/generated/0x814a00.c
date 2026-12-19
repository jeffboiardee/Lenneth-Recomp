#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x814a00

/* cocos2d_Sprite_init() */

undefined8 __thiscall cocos2d_Sprite_init(Sprite *self)

{
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5c8), self,0,lift_load(&PTR_ZERO_00bbff08, 0, 8));
  return 1;
}


static lift_fn_register lift_reg_cocos2d_Sprite_init(0x714a00UL, (void *)static_cast<undefined8 (*)(Sprite *)>(&cocos2d_Sprite_init));
