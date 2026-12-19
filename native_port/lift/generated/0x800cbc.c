#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeChildByTag @ 0x800cbc

/* cocos2d_Node_removeChildByTag(int, bool) */

void __thiscall cocos2d_Node_removeChildByTag(Node *self,int param_1,bool param_2)

{
  long lVar1;
  
  lVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x218), self,param_1);
  if (lVar1 == 0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00800cfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x270), self,lVar1,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_removeChildByTag(0x700cbcUL, (void *)static_cast<void (*)(Node *, int, bool)>(&cocos2d_Node_removeChildByTag));
