#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setNormalizedPosition @ 0x7ff35c

/* cocos2d_Node_setNormalizedPosition(cocos2d::Vec2 const&) */

void __thiscall cocos2d_Node_setNormalizedPosition(Node *self,Vec2 *param_1)

{
  ulong uVar1;
  undefined8 uVar2;
  
  uVar1 = (decltype(uVar1))cocos2d_Vec2_equals((Vec2 *)(((unsigned char *)self) + 0x44),param_1);
  if ((uVar1 & 1) == 0) {
    uVar2 = *(undefined8 *)param_1;
    *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0x101;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
    *(undefined8 *)(((unsigned char *)self) + 0x44) = uVar2;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setNormalizedPosition(0x6ff35cUL, (void *)static_cast<void (*)(Node *, Vec2 *)>(&cocos2d_Node_setNormalizedPosition));
