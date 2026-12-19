#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getParentToNodeTransform @ 0x80245c

/* cocos2d_Node_getParentToNodeTransform() const */

Node * __thiscall cocos2d_Node_getParentToNodeTransform(Node *self)

{
  long lVar1;
  Mat4 *this_00;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  if (((unsigned char *)self)[0x138] != (unsigned char)0x0) {
    this_00 = (Mat4 *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3d8), self);
    cocos2d_Mat4_getInversed(this_00);
    *(undefined8 *)(((unsigned char *)self) + 0x120) = uStack_40;
    *(undefined8 *)(((unsigned char *)self) + 0x118) = local_48;
    *(undefined8 *)(((unsigned char *)self) + 0x130) = uStack_30;
    *(undefined8 *)(((unsigned char *)self) + 0x128) = local_38;
    *(undefined8 *)(((unsigned char *)self) + 0x110) = uStack_50;
    *(undefined8 *)(((unsigned char *)self) + 0x108) = local_58;
    *(undefined8 *)(((unsigned char *)self) + 0x100) = uStack_60;
    *(undefined8 *)(((unsigned char *)self) + 0xf8) = local_68;
    cocos2d_Mat4_dtor((Mat4 *)&local_68);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x0;
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (Node *)(((unsigned char *)self) + 0xf8);
}


static lift_fn_register lift_reg_cocos2d_Node_getParentToNodeTransform(0x70245cUL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getParentToNodeTransform));
