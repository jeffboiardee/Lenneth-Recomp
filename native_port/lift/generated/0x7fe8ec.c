#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateOrderOfArrival @ 0x7fe8ec

/* cocos2d_Node_updateOrderOfArrival() */

void __thiscall cocos2d_Node_updateOrderOfArrival(Node *self)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = *(undefined4 *)(((unsigned char *)self) + 0x154);
  iVar2 = *(int *)lift_load(&PTR_s_globalOrderOfArrival_00bc0b18, 0, 8);
  *(int *)lift_load(&PTR_s_globalOrderOfArrival_00bc0b18, 0, 8) = iVar2 + 1;
  *(ulong *)(((unsigned char *)self) + 0x150) = CONCAT44(uVar1,iVar2 + 1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_updateOrderOfArrival(0x6fe8ecUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_updateOrderOfArrival));
