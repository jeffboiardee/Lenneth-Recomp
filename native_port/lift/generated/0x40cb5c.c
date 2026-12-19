#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectNode @ 0x40cb5c

/* ss_SsEffectNode_dtor() */

void __thiscall ss_SsEffectNode_dtor(SsEffectNode *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4248) + 0x10;
  ss_SsEffectBehavior_dtor((SsEffectBehavior *)(((unsigned char *)self) + 0x38));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc0c90) + 0x10;
  if (*(SimpleTree **)(((unsigned char *)self) + 0x10) != (SimpleTree *)0x0) {
                    /* try { // try from 0040cb98 to 0040cb9f has its CatchHandler @ 0040cbac */
    ss_SimpleTree_destroysub((SimpleTree *)self,*(SimpleTree **)(((unsigned char *)self) + 0x10));
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectNode_dtor(0x30cb5cUL, (void *)static_cast<void (*)(SsEffectNode *)>(&ss_SsEffectNode_dtor));
