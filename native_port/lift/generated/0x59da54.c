#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x59da54

/* Field_FldMmn_initvars_init() */

extern "C" void Field_FldMmn_initvars_init(void)

{
  (*(unsigned char *)lift_load(&PTR_s_minimap_req_00bc3320, 0, 8)) = 0;
  return;
}


static lift_fn_register lift_reg_Field_FldMmn_initvars_init(0x49da54UL, (void *)static_cast<void (*)()>(&Field_FldMmn_initvars_init));
