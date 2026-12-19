#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x543a40

/* Field_FMapSet_initvars_init() */

extern "C" void Field_FMapSet_initvars_init(void)

{
  *(uint32_t *)&DAT_00c02134 = (uint32_t)(0xffffffff);
  return;
}


static lift_fn_register lift_reg_Field_FMapSet_initvars_init(0x443a40UL, (void *)static_cast<void (*)()>(&Field_FMapSet_initvars_init));
