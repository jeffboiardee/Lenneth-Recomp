#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ignoreAnchorPointForPosition @ 0x3e12f8

/* cocos2d_Node_ignoreAnchorPointForPosition(bool) */

void __thiscall cocos2d_Node_ignoreAnchorPointForPosition(Node *self,bool param_1)

{
                    /* WARNING: Could not recover jumptable at 0x003e1304. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1e0), self,param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_ignoreAnchorPointForPosition(0x2e12f8UL, (void *)static_cast<void (*)(Node *, bool)>(&cocos2d_Node_ignoreAnchorPointForPosition));
