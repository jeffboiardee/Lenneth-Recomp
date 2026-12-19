#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDisplayFrame @ 0x40ae1c

/* cocos2d_Sprite_setDisplayFrame(cocos2d::SpriteFrame*) */

void cocos2d_Sprite_setDisplayFrame(SpriteFrame *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x0040ae24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x560), param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_setDisplayFrame(0x30ae1cUL, (void *)static_cast<void (*)(SpriteFrame *)>(&cocos2d_Sprite_setDisplayFrame));
