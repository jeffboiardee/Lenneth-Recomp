#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// disableCascadeOpacity @ 0x802c8c

/* cocos2d_Node_disableCascadeOpacity() */

void __thiscall cocos2d_Node_disableCascadeOpacity(Node *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160));
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
  ((unsigned char *)self)[0x1f0] = ((unsigned char *)self)[0x1f1];
  for (; puVar2 != puVar1; puVar2 = puVar2 + 1) {
    lift_icall((void *)(*(long *)*puVar2 + 0x488), (long *)*puVar2,0xff);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_disableCascadeOpacity(0x702c8cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_disableCascadeOpacity));
