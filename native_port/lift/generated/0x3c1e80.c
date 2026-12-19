#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// fastSet @ 0x3c1e80

void __thiscall thunk_0x3c1e80(Data *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_fastSet_00bb47d0, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1e80(0x2c1e80UL, (void *)static_cast<void (*)(Data *, uchar *, long)>(&thunk_0x3c1e80));
