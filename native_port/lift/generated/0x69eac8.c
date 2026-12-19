#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x69eac8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* revfeath_initvars_init() */

extern "C" void revfeath_initvars_init(void)

{
  *(uint64_t *)&DAT_00c112ec = (uint64_t)(0x380808000500000);
  *(uint64_t *)&_DAT_00c112fa = (uint64_t)(0x5000505050);
  *(uint32_t *)&DAT_00c11302 = (uint32_t)(0x1000);
  *(uint64_t *)&DAT_00c11308 = (uint64_t)(0x340404000500000);
  *(uint64_t *)&_DAT_00c11310 = (uint64_t)(0x303000600000001e);
  *(uint32_t *)&_DAT_00c112f4 = (uint32_t)(0);
  *(uint16_t *)&_DAT_00c112f8 = (uint16_t)(0);
  *(uint64_t *)&DAT_00c11318 = (uint64_t)(0x1000000000300030);
  *(uint64_t *)&_DAT_00c11324 = (uint64_t)(0x36020100028001e);
  *(uint64_t *)&_DAT_00c1132c = (uint64_t)(0x2f2f00900000001e);
  *(uint64_t *)&DAT_00c11334 = (uint64_t)(0x10000000042f0178);
  *(uint16_t *)&DAT_00c1133c = (uint16_t)(0);
  *(uint64_t *)&_DAT_00c11340 = (uint64_t)(0x36020100078001e);
  *(uint64_t *)&_DAT_00c11348 = (uint64_t)(0x783050000000001e);
  *(uint16_t *)&DAT_00c11320 = (uint16_t)(0);
  *(uint64_t *)&DAT_00c11350 = (uint64_t)(0x1000000004300180);
  *(uint16_t *)&DAT_00c11358 = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_revfeath_initvars_init(0x59eac8UL, (void *)static_cast<void (*)()>(&revfeath_initvars_init));
