#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBoundingBox @ 0x7ff728

/* cocos2d_Node_getBoundingBox() const */

void __thiscall cocos2d_Node_getBoundingBox(Node *self)

{
  long lVar1;
  AffineTransform *in_x2;
  alignas(8) unsigned char aRStack_60[0x18];
  alignas(8) unsigned char aRStack_48[0x10];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Rect_Rect((Rect *)aRStack_48,0.0,0.0,*(float *)(((unsigned char *)self) + 0x68),*(float *)(((unsigned char *)self) + 0x6c));
                    /* try { // try from 007ff76c to 007ff787 has its CatchHandler @ 007ff7b0 */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3e0), (Rect *)aRStack_60,self);
  cocos2d_RectApplyAffineTransform((cocos2d_Self *)aRStack_48,(Rect *)aRStack_60,in_x2);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getBoundingBox(0x6ff728UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getBoundingBox));
