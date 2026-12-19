#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getFrame @ 0x4140fc

/* ss_SsEffectRenderV2_getFrame() */

undefined4 __thiscall ss_SsEffectRenderV2_getFrame(SsEffectRenderV2 *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x58);
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_getFrame(0x3140fcUL, (void *)static_cast<undefined4 (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_getFrame));
