#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_gamma_significant @ 0x954e88

bool lift_c_png_gamma_significant(int param_1) LIFT_C_LABEL("png_gamma_significant");
bool lift_c_png_gamma_significant(int param_1)

{
  return 10000 < param_1 - 95000U;
}

static lift_fn_register lift_reg_lift_c_png_gamma_significant_854e88(0x854e88UL, (void *)static_cast<bool (*)(int)>(&lift_c_png_gamma_significant));
