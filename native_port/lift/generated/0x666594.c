#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x666594

/* fray_initvars_init() */

extern "C" void fray_initvars_init(void)

{
  DAT_00d52a34 = 0;
  *(uint64_t *)&DAT_00d52a40 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d52a48 = (uint64_t)(0);
  *(uint32_t *)&DAT_00d52a50 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a54 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a58 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a5c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a60 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a64 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a68 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a6c = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a70 = (uint32_t)(0);
  *(uint32_t *)&DAT_00d52a74 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_fray_initvars_init(0x566594UL, (void *)static_cast<void (*)()>(&fray_initvars_init));
