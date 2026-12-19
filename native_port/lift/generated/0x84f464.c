#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// retain @ 0x84f464

/* lift_c_cocos2d_Ref_retain() */

void __thiscall cocos2d_Ref_retain(Ref *self) LIFT_C_LABEL("cocos2d_Ref_retain");
/* lift_c_cocos2d_Ref_retain() */

void __thiscall cocos2d_Ref_retain(Ref *self)

{
  *(int *)(((unsigned char *)self) + 8) = *(int *)(((unsigned char *)self) + 8) + 1;
  return;
}

static lift_fn_register lift_reg_cocos2d_Ref_retain_74f464(0x74f464UL, (void *)static_cast<void (*)(Ref *)>(&cocos2d_Ref_retain));
