#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// buildVAO @ 0x3be160

void __thiscall thunk_0x3be160(MeshCommand *self)

{
  lift_icall((void *)&PTR_buildVAO_00bb2940, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be160(0x2be160UL, (void *)static_cast<void (*)(MeshCommand *)>(&thunk_0x3be160));
