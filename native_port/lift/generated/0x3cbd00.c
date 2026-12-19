#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setHasMipmaps @ 0x3cbd00

void thunk_0x3cbd00(Texture2D *param_1,bool param_2)

{
  lift_icall((void *)&PTR_setHasMipmaps_00bb9710, param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cbd00(0x2cbd00UL, (void *)static_cast<void (*)(Texture2D *, bool)>(&thunk_0x3cbd00));
