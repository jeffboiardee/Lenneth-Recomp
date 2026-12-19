#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator.new[] @ 0xd91928

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * operator_new____0xd91928(ulong param_1,nothrow_t *param_2)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


static lift_fn_register lift_reg_operator_new____0xd91928(0xc91928UL, reinterpret_cast<void *>(&operator_new____0xd91928));
