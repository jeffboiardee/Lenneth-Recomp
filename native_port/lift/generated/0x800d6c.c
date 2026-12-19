#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeAllChildrenWithCleanup @ 0x800d6c

/* cocos2d_Node_removeAllChildrenWithCleanup(bool) */

void __thiscall cocos2d_Node_removeAllChildrenWithCleanup(Node *self,bool param_1)

{
  unsigned char NVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160));
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
  if (puVar3 != puVar2) {
    NVar1 = ((unsigned char *)self)[0x1e0];
    while( true ) {
      if (NVar1 != (unsigned char)0x0) {
        lift_icall((void *)(*(long *)*puVar3 + 0x328), *puVar3);
        lift_icall((void *)(*(long *)*puVar3 + 800), *puVar3);
      }
      if (param_1) {
        lift_icall((void *)(*(long *)*puVar3 + 0x330), *puVar3);
      }
      lift_icall((void *)(*(long *)*puVar3 + 0x248), (long *)*puVar3,0);
      if (puVar2 == puVar3 + 1) break;
      NVar1 = ((unsigned char *)self)[0x1e0];
      puVar3 = (undefined8 *)(puVar3 + 1);
    }
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160));
    if (puVar3 != *(undefined8 **)(((unsigned char *)self) + 0x168)) {
      do {
        puVar2 = (undefined8 *)(puVar3 + 1);
        cocos2d_Ref_release((Ref *)*puVar3);
        puVar3 = (undefined8 *)(puVar2);
      } while (puVar2 != *(undefined8 **)(((unsigned char *)self) + 0x168));
      puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160));
    }
  }
  *(undefined8 **)(((unsigned char *)self) + 0x168) = puVar3;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_removeAllChildrenWithCleanup(0x700d6cUL, (void *)static_cast<void (*)(Node *, bool)>(&cocos2d_Node_removeAllChildrenWithCleanup));
