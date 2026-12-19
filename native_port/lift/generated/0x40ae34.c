#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// displayFrame @ 0x40ae34

/* cocos2d_Sprite_displayFrame() const */

void __thiscall cocos2d_Sprite_displayFrame(Sprite *self)

{
                    /* WARNING: Could not recover jumptable at 0x0040ae3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x578), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_displayFrame(0x30ae34UL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_displayFrame));
