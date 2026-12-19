#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SsPartState @ 0x411024

/* ss_SsPartState_SsPartState() */

void __thiscall ss_SsPartState_SsPartState(SsPartState *self)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2e08, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0xec) = 0xffffffff;
  *(undefined **)self = puVar1 + 0x10;
  ss_SsPartState_init(self);
  return;
}


static lift_fn_register lift_reg_ss_SsPartState_SsPartState(0x311024UL, (void *)static_cast<void (*)(SsPartState *)>(&ss_SsPartState_SsPartState));
