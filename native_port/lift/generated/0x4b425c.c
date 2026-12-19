#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// forceDeleteCocosNode_ScissorNode @ 0x4b425c

/* void forceDeleteCocosNode_ScissorNode(ScissorNode*&) */

void forceDeleteCocosNode_ScissorNode(ScissorNode **param_1)

{
  int iVar1;
  uint uVar2;
  long lVar3;
  Ref *self;
  
  if ((Ref *)*param_1 != (Ref *)0x0) {
    iVar1 = cocos2d_Ref_getReferenceCount((Ref *)*param_1);
    if (iVar1 == 0) {
      cocos2d_Ref_retain((Ref *)*param_1);
    }
    cocos2d_Ref_retain((Ref *)*param_1);
    lVar3 = lift_icall((void *)(*(long *)*param_1 + 0x250), *param_1);
    if (lVar3 != 0) {
      lift_icall((void *)(*(long *)*param_1 + 0x268), *param_1,1);
    }
    uVar2 = (decltype(uVar2))cocos2d_Ref_getReferenceCount((Ref *)*param_1);
    self = (Ref *)*param_1;
    while (1 < uVar2) {
      cocos2d_Ref_release(self);
      uVar2 = (decltype(uVar2))cocos2d_Ref_getReferenceCount((Ref *)*param_1);
      self = (Ref *)*param_1;
    }
    if (self != (Ref *)0x0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
    }
    *param_1 = (ScissorNode *)0x0;
  }
  return;
}


static lift_fn_register lift_reg_forceDeleteCocosNode_ScissorNode(0x3b425cUL, (void *)static_cast<void (*)(ScissorNode **)>(&forceDeleteCocosNode_ScissorNode));
