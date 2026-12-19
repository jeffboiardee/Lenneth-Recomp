#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// begin @ 0x4a966c

/* LiteDraw_begin() */

void __thiscall LiteDraw_begin(LiteDraw *self)

{
  DrawNode *this_00;
  
  this_00 = (DrawNode *)(*(DrawNode **)self);
  if (this_00 == (DrawNode *)0x0) {
    LiteDraw_reset(self,0x20000,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 8),true);
    this_00 = (DrawNode *)(*(DrawNode **)self);
  }
  cocos2d_DrawNode_clear(this_00);
  cocos2d_DrawNode_setBlendFunc(this_00,(BlendFunc *)lift_load(&PTR_ALPHA_NON_PREMULTIPLIED_00bc3fd0, 0, 8));
  return;
}


static lift_fn_register lift_reg_LiteDraw_begin(0x3a966cUL, (void *)static_cast<void (*)(LiteDraw *)>(&LiteDraw_begin));
