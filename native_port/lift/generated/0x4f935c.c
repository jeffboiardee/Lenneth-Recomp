#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// malloc_high @ 0x4f935c

/* malloc_high(unsigned long) */

/* NOTE: hand-fixed: `b malloc` tail call; Ghidra dropped the returned pointer. */
void *malloc_high(ulong param_1)

{
  return malloc(param_1);
}


static lift_fn_register lift_reg_malloc_high(0x3f935cUL, (void *)static_cast<void *(*)(ulong)>(&malloc_high));
