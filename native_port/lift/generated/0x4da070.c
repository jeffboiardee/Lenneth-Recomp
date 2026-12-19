#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGuColor @ 0x4da070

/* xpLibgpu_setGuColor(unsigned int) */

void xpLibgpu_setGuColor(uint param_1)

{
  *(uint32_t *)&DAT_00bf600c = (uint32_t)(param_1);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_setGuColor(0x3da070UL, (void *)static_cast<void (*)(uint)>(&xpLibgpu_setGuColor));
