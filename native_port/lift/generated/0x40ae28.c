#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getDisplayFrame @ 0x40ae28

/* cocos2d_Sprite_getDisplayFrame() const */

void __thiscall cocos2d_Sprite_getDisplayFrame(Sprite *self)

{
                    /* WARNING: Could not recover jumptable at 0x0040ae30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x578), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_getDisplayFrame(0x30ae28UL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_getDisplayFrame));
