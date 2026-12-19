#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6af590

/* drag_zb_initvars_init() */

extern "C" void drag_zb_initvars_init(void)

{
  *(uint64_t *)&DAT_00d531d8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d531e0 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_drag_zb_initvars_init(0x5af590UL, (void *)static_cast<void (*)()>(&drag_zb_initvars_init));
