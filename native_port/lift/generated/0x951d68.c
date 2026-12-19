#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_zstream_error @ 0x951d68

void lift_c_png_zstream_error(long param_1,undefined4 param_2) LIFT_C_LABEL("png_zstream_error");
void lift_c_png_zstream_error(long param_1,undefined4 param_2)

{
  if (*(long *)(param_1 + 0x1a8) != 0) {
    return;
  }
  switch(param_2) {
  default:
    *(char **)(param_1 + 0x1a8) = "unexpected zlib return code";
    return;
  case 1:
    *(char **)(param_1 + 0x1a8) = "unexpected end of LZ stream";
    return;
  case 2:
    *(char **)(param_1 + 0x1a8) = "missing LZ dictionary";
    return;
  case 0xfffffff9:
    *(char **)(param_1 + 0x1a8) = "unexpected zlib return";
    return;
  case 0xfffffffa:
    *(char **)(param_1 + 0x1a8) = "unsupported zlib version";
    return;
  case 0xfffffffb:
    *(char **)(param_1 + 0x1a8) = "truncated";
    return;
  case 0xfffffffc:
    *(char **)(param_1 + 0x1a8) = "insufficient memory";
    return;
  case 0xfffffffd:
    *(char **)(param_1 + 0x1a8) = "damaged LZ stream";
    return;
  case 0xfffffffe:
    *(char **)(param_1 + 0x1a8) = "bad parameters to zlib";
    return;
  case 0xffffffff:
    *(char **)(param_1 + 0x1a8) = "zlib IO error";
    return;
  }
}

static lift_fn_register lift_reg_lift_c_png_zstream_error_851d68(0x851d68UL, (void *)static_cast<void (*)(long, undefined4)>(&lift_c_png_zstream_error));
