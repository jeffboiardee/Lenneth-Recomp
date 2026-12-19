#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// decodeEncodedPvr @ 0x3bcda0

void thunk_0x3bcda0(uint *param_1,long param_2)

{
  lift_icall((void *)&PTR_decodeEncodedPvr_00bb1f60, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bcda0(0x2bcda0UL, (void *)static_cast<void (*)(uint *, long)>(&thunk_0x3bcda0));
