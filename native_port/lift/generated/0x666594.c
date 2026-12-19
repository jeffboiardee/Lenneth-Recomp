#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x666594

/* fray_initvars_init() */

extern "C" void fray_initvars_init(void)

{
  DAT_00d52a34 = 0;
  DAT_00d52a40 = 0;
  DAT_00d52a48 = 0;
  DAT_00d52a50 = 0;
  DAT_00d52a54 = 0;
  DAT_00d52a58 = 0;
  DAT_00d52a5c = 0;
  DAT_00d52a60 = 0;
  DAT_00d52a64 = 0;
  DAT_00d52a68 = 0;
  DAT_00d52a6c = 0;
  DAT_00d52a70 = 0;
  DAT_00d52a74 = 0;
  return;
}


static lift_fn_register lift_reg_fray_initvars_init(0x566594UL, (void *)static_cast<void (*)()>(&fray_initvars_init));
