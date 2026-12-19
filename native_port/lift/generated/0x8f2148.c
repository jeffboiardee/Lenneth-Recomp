#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_Stream_Close @ 0x8f2148

void FT_Stream_Close(long param_1)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 0x30) != (void *)0x0)) {
    lift_icall((void *)(param_1 + 0x30));
  }
  return;
}


static lift_fn_register lift_reg_FT_Stream_Close(0x7f2148UL, (void *)static_cast<void (*)(long)>(&FT_Stream_Close));
