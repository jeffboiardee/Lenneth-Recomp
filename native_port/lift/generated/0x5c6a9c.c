#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5c6a9c

/* MiniMap_MNMMES_initvars_init() */

extern "C" void MiniMap_MNMMES_initvars_init(void)

{
  free(lift_load_arg(&DAT_00d50690));
  *(uint64_t *)&DAT_00d50690 = (uint64_t)((void *)0x0);
  return;
}


static lift_fn_register lift_reg_MiniMap_MNMMES_initvars_init(0x4c6a9cUL, (void *)static_cast<void (*)()>(&MiniMap_MNMMES_initvars_init));
