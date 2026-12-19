#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// GLView @ 0x82d490

/* cocos2d_GLView_GLView() */

void __thiscall cocos2d_GLView_GLView(GLView *self)

{
  undefined8 uVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc18b0) + 0x10;
                    /* try { // try from 0082d4b8 to 0082d4db has its CatchHandler @ 0082d504 */
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0xc),0.0,0.0);
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x14),0.0,0.0);
  cocos2d_Rect_Rect((Rect *)(((unsigned char *)self) + 0x1c));
  uVar1 = (decltype(uVar1))NEON_fmov(0x3f800000,4);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = uVar1;
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 5;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_GLView_GLView(0x72d490UL, (void *)static_cast<void (*)(GLView *)>(&cocos2d_GLView_GLView));
