#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jdiv_round_up @ 0x98fcd0

long lift_c_jdiv_round_up(long param_1,long param_2) LIFT_C_LABEL("jdiv_round_up");
long lift_c_jdiv_round_up(long param_1,long param_2)

{
  long lVar1;
  
  lVar1 = 0;
  if (param_2 != 0) {
    lVar1 = (param_1 + param_2 + -1) / param_2;
  }
  return lVar1;
}

static lift_fn_register lift_reg_lift_c_jdiv_round_up_88fcd0(0x88fcd0UL, (void *)static_cast<long (*)(long, long)>(&lift_c_jdiv_round_up));
