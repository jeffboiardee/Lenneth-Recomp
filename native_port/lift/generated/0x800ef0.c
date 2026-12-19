#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// visit @ 0x800ef0

/* cocos2d_Node_visit() */

void __thiscall cocos2d_Node_visit(Node *self)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar2 = *(undefined8 *)(*(Director **)(((unsigned char *)self) + 0x180) + 0x198);
  uVar1 = (decltype(uVar1))cocos2d_Director_getMatrix(*(Director **)(((unsigned char *)self) + 0x180),0);
                    /* WARNING: Could not recover jumptable at 0x00800f30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x348), self,uVar2,uVar1,1);
  return;
}

static lift_fn_register lift_reg_cocos2d_Node_visit_700ef0(0x700ef0UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_visit));
