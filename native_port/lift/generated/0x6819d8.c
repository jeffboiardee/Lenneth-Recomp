#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6819d8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* valb2a_initvars_init() */

extern "C" void valb2a_initvars_init(void)

{
  DAT_00d52c98 = 0;
  DAT_00d52ca8 = 0;
  DAT_00d52ca0 = 0;
  uRam0000000000d52cb8 = 0;
  _DAT_00d52cb0 = 0;
  uRam0000000000d52cc8 = 0;
  DAT_00d52cc0 = 0;
  uRam0000000000d52cd8 = 0;
  _DAT_00d52cd0 = 0;
  uRam0000000000d52ce8 = 0;
  DAT_00d52ce0 = 0;
  uRam0000000000d52cf8 = 0;
  _DAT_00d52cf0 = 0;
  uRam0000000000d52d08 = 0;
  DAT_00d52d00 = 0;
  uRam0000000000d52d18 = 0;
  _DAT_00d52d10 = 0;
  uRam0000000000d52d28 = 0;
  DAT_00d52d20 = 0;
  uRam0000000000d52d38 = 0;
  _DAT_00d52d30 = 0;
  uRam0000000000d52d48 = 0;
  DAT_00d52d40 = 0;
  uRam0000000000d52d58 = 0;
  _DAT_00d52d50 = 0;
  _DAT_00d52d60 = 0;
  _DAT_00d52d68 = 0;
  DAT_00d52d70 = 0;
  DAT_00d52d84 = 0;
  _DAT_00d52d74 = 0;
  _DAT_00d52d7c = 0;
  _DAT_00d52d88 = 0;
  _DAT_00d52d90 = 0;
  DAT_00d52d98 = 0;
  DAT_00d52d9c = 0;
  DAT_00d52da0 = 0;
  DAT_00d52da4 = 0;
  DAT_00d52da8 = 0;
  DAT_00d52dac = 0;
  DAT_00d52db0 = 0;
  DAT_00d52db4 = 0;
  DAT_00d52db8 = 0;
  DAT_00d52dbc = 0;
  DAT_00d52dc0 = 0;
  DAT_00d52dc4 = 0;
  DAT_00d52dc8 = 0;
  DAT_00d52dd0 = 0;
  DAT_00d52dd8 = 0;
  DAT_00d52de0 = 0;
  DAT_00d52de8 = 0;
  DAT_00d52df8 = 0;
  DAT_00d52df0 = 0;
  DAT_00d52e08 = 0;
  DAT_00d52e00 = 0;
  DAT_00d52e0c = 0;
  DAT_00d52e10 = 0;
  return;
}


static lift_fn_register lift_reg_valb2a_initvars_init(0x5819d8UL, (void *)static_cast<void (*)()>(&valb2a_initvars_init));
