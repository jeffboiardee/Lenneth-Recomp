#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x800ed0

/* cocos2d_Node_draw() */

void __thiscall cocos2d_Node_draw(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x00800ee8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x338), self,*(undefined8 *)(*(long *)(((unsigned char *)self) + 0x180) + 0x198),((unsigned char *)self) + 0x74,1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_draw(0x700ed0UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_draw));
