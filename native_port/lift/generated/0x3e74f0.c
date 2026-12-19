#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PlayReverse @ 0x3e74f0

/* CSprSSBP_StInfoSSAE_PlayReverse(int, bool) */

lift_vreg CSprSSBP_StInfoSSAE_PlayReverse(StInfoSSAE *self,int param_1,bool param_2)

{
  lift_vreg auVar1;
  
  LIFT_LANE(auVar1, 12, 4) = 0;
  LIFT_LANE(auVar1, 8, 4) = param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
  ((unsigned char *)self)[0xa2] = (unsigned char)param_2;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa3) = 0x1;
  LIFT_LANE(auVar1, 0, 8) = 1;
  return auVar1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_PlayReverse(0x2e74f0UL, (void *)static_cast<lift_vreg (*)(StInfoSSAE *, int, bool)>(&CSprSSBP_StInfoSSAE_PlayReverse));
