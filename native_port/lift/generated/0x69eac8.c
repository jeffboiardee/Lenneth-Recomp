#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x69eac8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* revfeath_initvars_init() */

extern "C" void revfeath_initvars_init(void)

{
  DAT_00c112ec = 0x380808000500000;
  _DAT_00c112fa = 0x5000505050;
  DAT_00c11302 = 0x1000;
  DAT_00c11308 = 0x340404000500000;
  _DAT_00c11310 = 0x303000600000001e;
  _DAT_00c112f4 = 0;
  _DAT_00c112f8 = 0;
  DAT_00c11318 = 0x1000000000300030;
  _DAT_00c11324 = 0x36020100028001e;
  _DAT_00c1132c = 0x2f2f00900000001e;
  DAT_00c11334 = 0x10000000042f0178;
  DAT_00c1133c = 0;
  _DAT_00c11340 = 0x36020100078001e;
  _DAT_00c11348 = 0x783050000000001e;
  DAT_00c11320 = 0;
  DAT_00c11350 = 0x1000000004300180;
  DAT_00c11358 = 0;
  return;
}


static lift_fn_register lift_reg_revfeath_initvars_init(0x59eac8UL, (void *)static_cast<void (*)()>(&revfeath_initvars_init));
