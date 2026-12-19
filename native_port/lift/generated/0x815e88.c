#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// sortAllChildren @ 0x815e88

/* cocos2d_Sprite_sortAllChildren() */

void __thiscall cocos2d_Sprite_sortAllChildren(Sprite *self)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 *puVar3;
  _lambda_cocos2d__Node__cocos2d__Node___1_ a_Stack_40 [8];
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  if (((unsigned char *)self)[0x1e3] != (unsigned char)0x0) {
    std::
    __sort<cocos2d::Node::sortNodes<cocos2d::Node>(cocos2d::Vector<cocos2d::Node*>&)::_lambda(cocos2d::Node*,cocos2d::Node*)_1_&,cocos2d::Node**>
              (*(Node ***)(((unsigned char *)self) + 0x160),*(Node ***)(((unsigned char *)self) + 0x168),a_Stack_40);
    if (*(long *)(((unsigned char *)self) + 0x2d8) != 0) {
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
      for (puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160)); puVar3 != puVar1; puVar3 = puVar3 + 1) {
        lift_icall((void *)(*(long *)*puVar3 + 0x2a0), *puVar3);
      }
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x1e3) = 0x0;
  }
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_sortAllChildren(0x715e88UL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_sortAllChildren));
