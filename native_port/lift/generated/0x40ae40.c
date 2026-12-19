#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isDirty @ 0x40ae40

/* cocos2d_Sprite_isDirty() const */

unsigned long __thiscall cocos2d_Sprite_isDirty(Sprite *self)

{
  return ((unsigned char *)self)[0x2e0];
}


static lift_fn_register lift_reg_cocos2d_Sprite_isDirty(0x30ae40UL, (void *)static_cast<unsigned long (*)(Sprite *)>(&cocos2d_Sprite_isDirty));
