#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x94ed74 @ 0x94ed74

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void thunk_0x94ed74(void *__ptr)

{
  lift_icall((void *)&PTR_free_00bbd0b0, __ptr);
  return;
}


static lift_fn_register lift_reg_thunk_0x94ed74(0x84ed74UL, (void *)static_cast<void (*)(void *)>(&thunk_0x94ed74));
