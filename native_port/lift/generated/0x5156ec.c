#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5156ec

/* Camp_CmplUse_initvars_init() */

extern "C" void Camp_CmplUse_initvars_init(void)

{
  *(uint16_t *)&DAT_00d48bd0 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d48bd4 = (uint16_t)(0);
  DAT_00d48bd6 = 0;
  DAT_00d48bd8 = 0;
  *(uint16_t *)&DAT_00d48bdc = (uint16_t)(0);
  DAT_00d48be0 = 0;
  DAT_00d48be4 = 0;
  *(uint16_t *)&DAT_00d48be8 = (uint16_t)(0);
  DAT_00d48bec = 0;
  *(uint32_t *)&DAT_00d48bf0 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_Camp_CmplUse_initvars_init(0x4156ecUL, (void *)static_cast<void (*)()>(&Camp_CmplUse_initvars_init));
