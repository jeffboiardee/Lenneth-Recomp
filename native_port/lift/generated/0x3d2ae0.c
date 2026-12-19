#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator= @ 0x3d2ae0

void __thiscall thunk_0x3d2ae0(Size *self,Size *param_1)

{
  lift_icall((void *)&PTR_operator__00bbce00, self, param_1);
  return;
}


