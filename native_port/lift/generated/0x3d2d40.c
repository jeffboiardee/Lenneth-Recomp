#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// detectFormat @ 0x3d2d40

void __thiscall thunk_0x3d2d40(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_detectFormat_00bbcf30, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2d40(0x2d2d40UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3d2d40));
