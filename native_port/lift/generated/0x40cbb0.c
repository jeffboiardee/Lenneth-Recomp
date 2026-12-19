#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectNode @ 0x40cbb0

/* ss_SsEffectNode_dtor() */

void __thiscall ss_SsEffectNode_dtor__0x40cbb0(SsEffectNode *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4248) + 0x10;
  ss_SsEffectBehavior_dtor((SsEffectBehavior *)(((unsigned char *)self) + 0x38));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc0c90) + 0x10;
  if (*(SimpleTree **)(((unsigned char *)self) + 0x10) != (SimpleTree *)0x0) {
                    /* try { // try from 0040cbec to 0040cbf3 has its CatchHandler @ 0040cc04 */
    ss_SimpleTree_destroysub((SimpleTree *)self,*(SimpleTree **)(((unsigned char *)self) + 0x10));
  }
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectNode_dtor__0x40cbb0(0x30cbb0UL, (void *)static_cast<void (*)(SsEffectNode *)>(&ss_SsEffectNode_dtor__0x40cbb0));
