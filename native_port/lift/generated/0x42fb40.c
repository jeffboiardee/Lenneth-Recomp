#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CMenuMakerLogo @ 0x42fb40

/* thunk_0x42fb40() */

void __thiscall thunk_0x42fb40(CMenuMakerLogo *self)

{
  lift_icall((void *)&PTR__CMenuBase_00bb8f30, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x42fb40(0x32fb40UL, (void *)static_cast<void (*)(CMenuMakerLogo *)>(&thunk_0x42fb40));
