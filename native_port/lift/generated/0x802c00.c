#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCascadeOpacityEnabled @ 0x802c00

/* cocos2d_Node_setCascadeOpacityEnabled(bool) */

void __thiscall cocos2d_Node_setCascadeOpacityEnabled(Node *self,bool param_1)

{
  if (((unsigned char *)self)[0x1f9] == (unsigned char)param_1) {
    return;
  }
  ((unsigned char *)self)[0x1f9] = (unsigned char)param_1;
  if (param_1) {
                    /* WARNING: Could not recover jumptable at 0x00802c24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4f0), self);
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00802c2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4f8), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setCascadeOpacityEnabled(0x702c00UL, (void *)static_cast<void (*)(Node *, bool)>(&cocos2d_Node_setCascadeOpacityEnabled));
