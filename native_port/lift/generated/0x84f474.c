#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// release @ 0x84f474

/* cocos2d_Ref_release() */

void __thiscall cocos2d_Ref_release(Ref *self)

{
  int iVar1;
  
  iVar1 = *(int *)(((unsigned char *)self) + 8);
  *(int *)(((unsigned char *)self) + 8) = iVar1 + -1;
  if ((self == (Ref *)0x0) || (iVar1 + -1 != 0)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0084f490. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Ref_release(0x74f474UL, (void *)static_cast<void (*)(Ref *)>(&cocos2d_Ref_release));
