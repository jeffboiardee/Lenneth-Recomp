#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jround_up @ 0x98fce0

long jround_up(long param_1,long param_2)

{
  long lVar1;
  
  lVar1 = 0;
  if (param_2 != 0) {
    lVar1 = (param_2 + -1 + param_1) / param_2;
  }
  return lVar1 * param_2;
}


static lift_fn_register lift_reg_jround_up(0x88fce0UL, (void *)static_cast<long (*)(long, long)>(&jround_up));
