#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FileUtils @ 0x3c77f0

void __thiscall thunk_0x3c77f0(FileUtils *self)

{
  lift_icall((void *)&PTR__FileUtils_00bb7488, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c77f0(0x2c77f0UL, (void *)static_cast<void (*)(FileUtils *)>(&thunk_0x3c77f0));
