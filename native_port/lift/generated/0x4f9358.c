#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// free_align @ 0x4f9358

/* free_align(void*) */

void free_align(void *param_1)

{
  lift_icall((void *)&PTR_free_00bbd0b0, param_1);
  return;
}


static lift_fn_register lift_reg_free_align(0x3f9358UL, (void *)static_cast<void (*)(void *)>(&free_align));
