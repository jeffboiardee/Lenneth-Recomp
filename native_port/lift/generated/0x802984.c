#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateTransform @ 0x802984

/* cocos2d_Node_updateTransform() */

void __thiscall cocos2d_Node_updateTransform(Node *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
  for (puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160)); puVar2 != puVar1; puVar2 = puVar2 + 1) {
    lift_icall((void *)(*(long *)*puVar2 + 0x3d0), *puVar2);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_updateTransform(0x702984UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_updateTransform));
