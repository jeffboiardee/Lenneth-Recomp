#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OutQuad @ 0x4110a8

/* ss_OutQuad(double, double, double, double) */

lift_vreg ss_OutQuad(double param_1,double param_2,double param_3,double param_4)

{
  double dVar1;
  lift_vreg auVar2;
  
  if (param_2 == 0.0) {
    return ZEXT816(0);
  }
  dVar1 = param_2;
  if (param_1 <= param_2) {
    dVar1 = param_1;
  }
  LIFT_LANE(auVar2, 8, 8) = 0;
  LIFT_LANE(auVar2, 0, 8) = param_4 - (param_3 - param_4) * (dVar1 / param_2) * (dVar1 / param_2 + -2.0);
  return auVar2;
}


static lift_fn_register lift_reg_ss_OutQuad(0x3110a8UL, (void *)static_cast<lift_vreg (*)(double, double, double, double)>(&ss_OutQuad));
