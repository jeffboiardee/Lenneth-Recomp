#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// etc1_pkm_get_width @ 0x8683ac

extern "C" undefined2 etc1_pkm_get_width(long param_1)

{
  return CONCAT11(*(undefined1 *)(param_1 + 0xc),*(undefined1 *)(param_1 + 0xd));
}


static lift_fn_register lift_reg_etc1_pkm_get_width(0x7683acUL, (void *)static_cast<undefined2 (*)(long)>(&etc1_pkm_get_width));
