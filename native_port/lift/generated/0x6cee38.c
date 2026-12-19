#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6cee38

/* kimera_initvars_init() */

extern "C" void kimera_initvars_init(void)

{
  *(uint64_t *)&DAT_00d53688 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53690 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d53698 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d536a0 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d536a8 = (uint64_t)(0);
  *(uint64_t *)&DAT_00d536b0 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_kimera_initvars_init(0x5cee38UL, (void *)static_cast<void (*)()>(&kimera_initvars_init));
