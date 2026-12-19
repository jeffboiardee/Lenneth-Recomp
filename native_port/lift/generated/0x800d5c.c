#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeAllChildren @ 0x800d5c

/* cocos2d_Node_removeAllChildren() */

void __thiscall cocos2d_Node_removeAllChildren(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x00800d68. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x290), self,1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_removeAllChildren(0x700d5cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_removeAllChildren));
