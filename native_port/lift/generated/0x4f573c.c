#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitMatrixStack @ 0x4f573c

/* xpLibgte_InitMatrixStack() */

extern "C" void xpLibgte_InitMatrixStack(void)

{
  *(uint32_t *)&DAT_00c262c4 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_xpLibgte_InitMatrixStack(0x3f573cUL, (void *)static_cast<void (*)()>(&xpLibgte_InitMatrixStack));
