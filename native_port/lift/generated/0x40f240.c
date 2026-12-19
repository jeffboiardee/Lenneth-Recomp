#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// particleDelete @ 0x40f240

/* ss_particleDelete(SsEffectRenderAtom*) */

undefined8 ss_particleDelete(SsEffectRenderAtom *param_1)

{
  if (((unsigned char *)param_1)[0x31] == (unsigned char)0x0) {
    return 0;
  }
  if (((unsigned char *)param_1)[0x30] != (unsigned char)0x0) {
    if (0.0 < *(float *)(((unsigned char *)param_1) + 0x3c)) {
      return 0;
    }
    ((unsigned char *)param_1)[0x30] = (unsigned char)0x0;
  }
  return 1;
}


static lift_fn_register lift_reg_ss_particleDelete(0x30f240UL, (void *)static_cast<undefined8 (*)(SsEffectRenderAtom *)>(&ss_particleDelete));
