#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~bootpspScene @ 0x419074

/* bootpspScene_dtor() */

void __thiscall bootpspScene_dtor(bootpspScene *self)

{
  return;
}


static lift_fn_register lift_reg_bootpspScene_dtor(0x319074UL, (void *)static_cast<void (*)(bootpspScene *)>(&bootpspScene_dtor));
