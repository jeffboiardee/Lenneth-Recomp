#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// SS5Manager @ 0x404e08

/* ss_SS5Manager_SS5Manager() */

void __thiscall ss_SS5Manager_SS5Manager(SS5Manager *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined2 *)(((unsigned char *)self) + 0x2c) = 1;
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_SS5Manager(0x304e08UL, (void *)static_cast<void (*)(SS5Manager *)>(&ss_SS5Manager_SS5Manager));
