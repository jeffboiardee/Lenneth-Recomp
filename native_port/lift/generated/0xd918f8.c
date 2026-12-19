#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// __dynamic_cast @ 0xd918f8

/* WARNING: Control flow encountered bad instruction data */

void lift_dynamic_cast(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

static lift_fn_register lift_reg_lift_dynamic_cast_c918f8(0xc918f8UL, (void *)static_cast<void (*)()>(&lift_dynamic_cast));
