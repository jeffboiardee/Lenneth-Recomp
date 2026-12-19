#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCameraMask @ 0x80331c

/* cocos2d_Node_setCameraMask(unsigned short, bool) */

void __thiscall cocos2d_Node_setCameraMask(Node *self,ushort param_1,bool param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  *(ushort *)(((unsigned char *)self) + 0x1fa) = param_1;
  if (param_2) {
    puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x168));
    for (puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x160)); puVar2 != puVar1; puVar2 = puVar2 + 1) {
      lift_icall((void *)(*(long *)*puVar2 + 0x4e0), (long *)*puVar2,param_1,1);
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setCameraMask(0x70331cUL, (void *)static_cast<void (*)(Node *, ushort, bool)>(&cocos2d_Node_setCameraMask));
