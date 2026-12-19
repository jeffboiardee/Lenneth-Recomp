#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// THROW_ERROR_MESSAGE_MAIN @ 0x4160dc

/* ss_THROW_ERROR_MESSAGE_MAIN(lift_string const&, char const*, unsigned long) */

void ss_THROW_ERROR_MESSAGE_MAIN(void *param_1,char *param_2,ulong param_3)

{
  return;
}


static lift_fn_register lift_reg_ss_THROW_ERROR_MESSAGE_MAIN(0x3160dcUL, (void *)static_cast<void (*)(void *, char *, ulong)>(&ss_THROW_ERROR_MESSAGE_MAIN));
