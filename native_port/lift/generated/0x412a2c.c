#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// compare_priority @ 0x412a2c

/* ss_compare_priority(SsEffectEmitter*, SsEffectEmitter*) */

bool ss_compare_priority__0x412a2c(SsEffectEmitter *param_1,SsEffectEmitter *param_2)

{
  if ((*(int *)(((unsigned char *)param_1) + 0x68) == *(int *)(((unsigned char *)param_2) + 0x68)) &&
     (*(int *)(((unsigned char *)param_1) + 0x218) < *(int *)(((unsigned char *)param_2) + 0x218))) {
    return true;
  }
  return *(int *)(((unsigned char *)param_1) + 0x68) < *(int *)(((unsigned char *)param_2) + 0x68);
}


static lift_fn_register lift_reg_ss_compare_priority__0x412a2c(0x312a2cUL, reinterpret_cast<void *>(&ss_compare_priority__0x412a2c));
