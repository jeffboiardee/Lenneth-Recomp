#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertToWorldSpaceAR @ 0x8027f4

/* cocos2d_Node_convertToWorldSpaceAR(cocos2d::Vec2 const&) const */

void __thiscall cocos2d_Node_convertToWorldSpaceAR(Node *self,Vec2 *param_1)

{
  undefined8 local_18;
  
  local_18 = CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)param_1)) +
                      lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x58))),
                      lift_f32lo(*(undefined8 *)((unsigned char *)param_1)) + lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x58)));
                    /* try { // try from 00802810 to 00802817 has its CatchHandler @ 00802824 */
  cocos2d_Node_convertToWorldSpace(self,(Vec2 *)&local_18);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_convertToWorldSpaceAR(0x7027f4UL, (void *)static_cast<void (*)(Node *, Vec2 *)>(&cocos2d_Node_convertToWorldSpaceAR));
