#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initialize @ 0x87b128

/* lift_c_cocos2d_RenderState_initialize() */

void cocos2d_RenderState_initialize(void) LIFT_C_LABEL("cocos2d_RenderState_initialize");
/* lift_c_cocos2d_RenderState_initialize() */

void cocos2d_RenderState_initialize(void)

{
  undefined *puVar1;
  Ref *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  if (*(long *)lift_load(&PTR__defaultState_00bc15e8, 0, 8) == 0) {
    self = (Ref *)cocos2d_RenderState_StateBlock_create();
    *(Ref **)puVar1 = self;
    if (self != (Ref *)0x0) {
      cocos2d_Ref_retain(self);
      return;
    }
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_initialize_77b128(0x77b128UL, (void *)static_cast<void (*)()>(&cocos2d_RenderState_initialize));
