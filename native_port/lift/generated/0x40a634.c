#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CustomSprite @ 0x40a634

/* ss_CustomSprite_dtor() */

void __thiscall ss_CustomSprite_dtor(CustomSprite *self)

{
  undefined *puVar1;
  
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc1850) + 0x638;
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1850) + 0x10;
  *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar1;
  if (*(long **)(((unsigned char *)self) + 0x5f0) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x5f0) + 8), *(long **)(((unsigned char *)self) + 0x5f0));
    *(undefined8 *)(((unsigned char *)self) + 0x5f0) = 0;
  }
  if (*(Ref **)(((unsigned char *)self) + 0x4f8) != (Ref *)0x0) {
                    /* try { // try from 0040a67c to 0040a67f has its CatchHandler @ 0040a6a4 */
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x4f8));
    *(undefined8 *)(((unsigned char *)self) + 0x4f8) = 0;
  }
  ss_SsPartState_dtor((SsPartState *)(((unsigned char *)self) + 0x5f8));
  cocos2d_Mat4_dtor((Mat4 *)(((unsigned char *)self) + 0x500));
  cocos2d_Sprite_dtor((Sprite *)self);
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_dtor(0x30a634UL, (void *)static_cast<void (*)(CustomSprite *)>(&ss_CustomSprite_dtor));
