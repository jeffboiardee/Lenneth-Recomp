#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// compare_priority @ 0x40fc64

/* ss_compare_priority(SsEffectDrawBatch*, SsEffectDrawBatch*) */

bool ss_compare_priority(SsEffectDrawBatch *param_1,SsEffectDrawBatch *param_2)

{
  return *(int *)param_1 < *(int *)param_2;
}


static lift_fn_register lift_reg_ss_compare_priority(0x30fc64UL, (void *)static_cast<bool (*)(SsEffectDrawBatch *, SsEffectDrawBatch *)>(&ss_compare_priority));
