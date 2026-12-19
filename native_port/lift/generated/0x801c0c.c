#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNodeToParentAffineTransform @ 0x801c0c

/* cocos2d_Node_getNodeToParentAffineTransform(cocos2d::Node*) const */

void cocos2d_Node_getNodeToParentAffineTransform__0x801c0c(Node *param_1)

{
  long lVar1;
  long *in_x1;
  AffineTransform *in_x2;
  cocos2d_Self *in_x8;
  long *plVar2;
  alignas(8) unsigned char aAStack_68[0x18];
  undefined8 local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x3e0), param_1);
  for (plVar2 = (long *)(*(long **)(((unsigned char *)param_1) + 0x178)); (plVar2 != (long *)0x0 && (plVar2 != in_x1));
      plVar2 = (long *)lift_icall((void *)(*plVar2 + 0x250), plVar2)) {
    lift_icall((void *)(*plVar2 + 0x3e0), aAStack_68,plVar2);
    cocos2d_AffineTransformConcat(in_x8,aAStack_68,in_x2);
    *(undefined8 *)(((unsigned char *)in_x8) + 0x10) = local_40;
    *(undefined8 *)(((unsigned char *)in_x8) + 8) = uStack_48;
    *(undefined8 *)in_x8 = local_50;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getNodeToParentAffineTransform(0x701c0cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getNodeToParentAffineTransform__0x801c0c));
