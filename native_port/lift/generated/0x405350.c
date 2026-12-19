#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUseOffscreenRendering @ 0x405350

/* ss_SS5Manager_setUseOffscreenRendering(bool) */

void __thiscall ss_SS5Manager_setUseOffscreenRendering(SS5Manager *self,bool param_1)

{
  ((unsigned char *)self)[0x2d] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_ss_SS5Manager_setUseOffscreenRendering(0x305350UL, (void *)static_cast<void (*)(SS5Manager *, bool)>(&ss_SS5Manager_setUseOffscreenRendering));
