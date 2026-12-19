#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLoopCount @ 0x4004f0

/* fine_lib_Lib_CRISoundManager_setLoopCount(int, int) */

void __thiscall
fine_lib_Lib_CRISoundManager_setLoopCount(Lib_CRISoundManager *self,int param_1,int param_2)

{
  if ((uint)param_1 < 4) {
    criAtomExPlayer_LimitLoopCount(*(undefined8 *)(((unsigned char *)self) + (long)param_1 * 8),param_2);
    return;
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_setLoopCount(0x3004f0UL, (void *)static_cast<void (*)(Lib_CRISoundManager *, int, int)>(&fine_lib_Lib_CRISoundManager_setLoopCount));
