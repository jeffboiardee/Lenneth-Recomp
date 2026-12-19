#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// compare_life @ 0x411b18

/* ss_compare_life(ss::emitPattern&, ss::emitPattern&) */

bool ss_compare_life(emitPattern *param_1,emitPattern *param_2)

{
  if ((*(int *)(((unsigned char *)param_1) + 4) == *(int *)(((unsigned char *)param_2) + 4)) && (*(int *)param_1 < *(int *)param_2)) {
    return true;
  }
  return *(int *)(((unsigned char *)param_1) + 4) < *(int *)(((unsigned char *)param_2) + 4);
}


static lift_fn_register lift_reg_ss_compare_life(0x311b18UL, (void *)static_cast<bool (*)(emitPattern *, emitPattern *)>(&ss_compare_life));
