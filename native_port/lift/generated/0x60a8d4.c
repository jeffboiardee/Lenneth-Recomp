#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x60a8d4

/* BtlMagic_initvars_init() */

extern "C" void BtlMagic_initvars_init(void)

{
  *(undefined4 *)lift_load(&PTR_magic_bankid_00bc10a8, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_BtlMagic_initvars_init(0x50a8d4UL, (void *)static_cast<void (*)()>(&BtlMagic_initvars_init));
