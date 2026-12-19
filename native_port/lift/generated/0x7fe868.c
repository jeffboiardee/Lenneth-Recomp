#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLocalZOrder @ 0x7fe868

/* cocos2d_Node_setLocalZOrder(int) */

void __thiscall cocos2d_Node_setLocalZOrder__0x7fe868(Node *self,int param_1)

{
  int iVar1;
  long *plVar2;
  
  iVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x30), self);
  if (iVar1 == param_1) {
    return;
  }
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x28), self,param_1);
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x178));
  if (plVar2 != (long *)0x0) {
    lift_icall((void *)(*plVar2 + 0x298), plVar2,self,param_1);
  }
  cocos2d_EventDispatcher_setDirtyForNode(*(EventDispatcher **)(((unsigned char *)self) + 0x1d8),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setLocalZOrder(0x6fe868UL, (void *)static_cast<void (*)(Node *, int)>(&cocos2d_Node_setLocalZOrder__0x7fe868));
