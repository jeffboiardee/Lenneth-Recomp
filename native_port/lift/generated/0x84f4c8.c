#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getReferenceCount @ 0x84f4c8

/* cocos2d_Ref_getReferenceCount() const */

undefined4 __thiscall cocos2d_Ref_getReferenceCount(Ref *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 8);
}


static lift_fn_register lift_reg_cocos2d_Ref_getReferenceCount(0x74f4c8UL, (void *)static_cast<undefined4 (*)(Ref *)>(&cocos2d_Ref_getReferenceCount));
