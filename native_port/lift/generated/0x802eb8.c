#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// disableCascadeColor @ 0x802eb8

/* cocos2d_Node_disableCascadeColor() */

void __thiscall cocos2d_Node_disableCascadeColor(Node *self)

{
  undefined8 *puVar1;
  undefined *puVar2;
  undefined8 *puVar3;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_WHITE_00bc3bb8, 0, 8);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
  for (puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160)); puVar3 != puVar1; puVar3 = puVar3 + 1) {
    lift_icall((void *)(*(long *)*puVar3 + 0x4b8), (long *)*puVar3,puVar2);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_disableCascadeColor(0x702eb8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_disableCascadeColor));
