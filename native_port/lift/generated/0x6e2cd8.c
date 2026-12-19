#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6e2cd8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* will_initvars_init() */

extern "C" void will_initvars_init(void)

{
  uRam0000000000d53890 = 0;
  _DAT_00d53888 = 0;
  uRam0000000000d538a0 = 0;
  _DAT_00d53898 = 0;
  uRam0000000000d53870 = 0;
  _DAT_00d53868 = 0;
  uRam0000000000d53880 = 0;
  _DAT_00d53878 = 0;
  _DAT_00d53850 = 0;
  _DAT_00d53848 = 0;
  uRam0000000000d53860 = 0;
  _DAT_00d53858 = 0;
  _DAT_00d53840 = 0;
  _DAT_00d53838 = 0;
  _DAT_00d538b0 = 0;
  _DAT_00d538a8 = 0;
  uRam0000000000d538c0 = 0;
  _DAT_00d538b8 = 0;
  uRam0000000000d538d0 = 0;
  _DAT_00d538c8 = 0;
  return;
}


static lift_fn_register lift_reg_will_initvars_init(0x5e2cd8UL, (void *)static_cast<void (*)()>(&will_initvars_init));
