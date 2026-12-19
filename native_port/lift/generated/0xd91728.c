#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// rand @ 0xd91728

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int rand__0xd91728(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


static lift_fn_register lift_reg_rand(0xc91728UL, (void *)static_cast<int (*)()>(&rand__0xd91728));
