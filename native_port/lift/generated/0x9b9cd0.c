#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateReset @ 0x9b9cd0

undefined8 lift_c_inflateReset(long param_1) LIFT_C_LABEL("inflateReset");
undefined8 lift_c_inflateReset(long param_1)

{
  undefined8 uVar1;
  long lVar2;
  
  if ((param_1 == 0) || (lVar2 = *(long *)(param_1 + 0x38), lVar2 == 0)) {
    return 0xfffffffe;
  }
  *(undefined4 *)(lVar2 + 0x34) = 0;
  *(undefined4 *)(lVar2 + 0x38) = 0;
  *(undefined4 *)(lVar2 + 0x3c) = 0;
  uVar1 = (decltype(uVar1))inflateResetKeep(param_1);
  return uVar1;
}

static lift_fn_register lift_reg_lift_c_inflateReset_8b9cd0(0x8b9cd0UL, (void *)static_cast<undefined8 (*)(long)>(&lift_c_inflateReset));
