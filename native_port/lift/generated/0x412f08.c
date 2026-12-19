#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getEffectTimeLength @ 0x412f08

/* ss_SsEffectRenderV2_getEffectTimeLength() */

undefined8 __thiscall ss_SsEffectRenderV2_getEffectTimeLength(SsEffectRenderV2 *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x68);
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_getEffectTimeLength(0x312f08UL, (void *)static_cast<undefined8 (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_getEffectTimeLength));
