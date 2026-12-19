#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// insertChild @ 0x800a60

/* cocos2d_Node_insertChild(cocos2d::Node*, int) */

void __thiscall cocos2d_Node_insertChild(Node *self,Node *param_1,int param_2)

{
  undefined8 *puVar1;
  long lVar2;
  Node *local_40;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1e3) = 0x1;
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
  local_40 = (Node *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x170)) {
    lift_vector_push_back<cocos2d::Node*>((void *)(((unsigned char *)self) + 0x160),
               &local_40);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x168) = puVar1 + 1;
  }
  cocos2d_Ref_retain((Ref *)local_40);
  lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x28), param_1,param_2);
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_insertChild(0x700a60UL, (void *)static_cast<void (*)(Node *, Node *, int)>(&cocos2d_Node_insertChild));
