#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4B @ 0x8600b0

/* cocos2d_Color4B_Color4B(cocos2d::Color3B const&, unsigned char) */

void __thiscall cocos2d_Color4B_Color4B(Color4B *self,Color3B *param_1,uchar param_2)

{
  alignas(8) unsigned char CVar1[0x4];
  
  (*(unsigned char *)self) = *(unsigned char *)param_1;
  ((unsigned char *)self)[1] = *(unsigned char *)(((unsigned char *)param_1) + 1);
  lift_store(&CVar1, (uint64_t)(*(unsigned char *)(((unsigned char *)param_1) + 2)));
  ((unsigned char *)self)[3] = (unsigned char)param_2;
  ((unsigned char *)self)[2] = CVar1;
  return;
}

static lift_fn_register lift_reg_cocos2d_Color4B_Color4B_7600b0(0x7600b0UL, (void *)static_cast<void (*)(Color4B *, Color3B *, uchar)>(&cocos2d_Color4B_Color4B));
