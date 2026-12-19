#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeChildByName @ 0x800d0c

/* cocos2d_Node_removeChildByName(lift_string const&, bool) */

void __thiscall cocos2d_Node_removeChildByName(Node *self,void *param_1,bool param_2)

{
  long lVar1;
  
  lVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x220), self);
  if (lVar1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00800d4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x270), self,lVar1,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_removeChildByName(0x700d0cUL, (void *)static_cast<void (*)(Node *, void *, bool)>(&cocos2d_Node_removeChildByName));
