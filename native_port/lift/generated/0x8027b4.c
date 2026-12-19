#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertToNodeSpaceAR @ 0x8027b4

/* cocos2d_Node_convertToNodeSpaceAR(cocos2d::Vec2 const&) const */

void __thiscall cocos2d_Node_convertToNodeSpaceAR(Node *self,Vec2 *param_1)

{
  undefined8 *in_x8;
  undefined8 local_28;
  
  cocos2d_Node_convertToNodeSpace(self,param_1);
  *in_x8 = CONCAT44(lift_f32hi((uint64_t)(local_28)) -
                    lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x58))),
                    lift_f32lo((uint64_t)(local_28)) - lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x58)));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_convertToNodeSpaceAR(0x7027b4UL, (void *)static_cast<void (*)(Node *, Vec2 *)>(&cocos2d_Node_convertToNodeSpaceAR));
