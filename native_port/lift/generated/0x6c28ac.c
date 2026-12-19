#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6c28ac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* gabrie_initvars_init() */

extern "C" void gabrie_initvars_init(void)

{
  DAT_00d53558 = 0;
  DAT_00d53570 = 0;
  DAT_00d53571 = 0;
  DAT_00d53559 = 0;
  DAT_00d53574 = 0;
  *(uint32_t *)&_DAT_00d5355c = (uint32_t)(0);
  *(uint16_t *)&_DAT_00d53560 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d53578 = (uint16_t)(0);
  *(uint16_t *)&DAT_00d5357c = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_gabrie_initvars_init(0x5c28acUL, (void *)static_cast<void (*)()>(&gabrie_initvars_init));
