#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ZipFile @ 0x3c36d0

void __thiscall thunk_0x3c36d0(ZipFile *self,void *param_1,void *param_2)

{
  lift_icall((void *)&PTR_ZipFile_00bb53f8, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c36d0(0x2c36d0UL, (void *)static_cast<void (*)(ZipFile *, void *, void *)>(&thunk_0x3c36d0));
