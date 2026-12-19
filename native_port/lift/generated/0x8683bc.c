#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// etc1_pkm_get_height @ 0x8683bc

extern "C" undefined2 etc1_pkm_get_height(long param_1)

{
  return CONCAT11(*(undefined1 *)(param_1 + 0xe),*(undefined1 *)(param_1 + 0xf));
}


static lift_fn_register lift_reg_etc1_pkm_get_height(0x7683bcUL, (void *)static_cast<undefined2 (*)(long)>(&etc1_pkm_get_height));
