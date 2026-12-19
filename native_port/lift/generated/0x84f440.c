#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Ref @ 0x84f440

/* cocos2d_Ref_Ref() */

void __thiscall cocos2d_Ref_Ref(Ref *self)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1188, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 8) = 1;
  *(undefined **)self = puVar1 + 0x10;
  return;
}


static lift_fn_register lift_reg_cocos2d_Ref_Ref(0x74f440UL, (void *)static_cast<void (*)(Ref *)>(&cocos2d_Ref_Ref));
