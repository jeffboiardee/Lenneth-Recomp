#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setNodeFunc @ 0x4ac9f8

/* FLabel_setNodeFunc(cocos2d::Node*, bool) */

void FLabel_setNodeFunc(Node *param_1,bool param_2)

{
  CHAR_DATA *self;
  undefined8 *puVar1;
  undefined8 *puVar2;
  ulong uVar3;
  
  puVar1 = (undefined8 *)(*(undefined8 **)param_1);
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 8));
  *(Node **)(((unsigned char *)param_1) + 0x30) = (Node *)(ulong)param_2;
  if (puVar2 != puVar1) {
    uVar3 = 0;
    self = (CHAR_DATA *)*puVar1;
    while( true ) {
      if (self != (CHAR_DATA *)0x0) {
        FontCharManager_CHAR_DATA_setParentNode(self,(Node *)(ulong)param_2,-0x80000000);
        puVar1 = (undefined8 *)(*(undefined8 **)param_1);
        puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 8));
      }
      uVar3 = uVar3 + 1;
      if ((ulong)((long)puVar2 - (long)puVar1 >> 3) <= uVar3) break;
      self = (CHAR_DATA *)puVar1[uVar3];
    }
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setNodeFunc(0x3ac9f8UL, (void *)static_cast<void (*)(Node *, bool)>(&FLabel_setNodeFunc));
