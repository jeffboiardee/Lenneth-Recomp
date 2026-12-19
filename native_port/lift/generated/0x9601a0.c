#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_default_read_data @ 0x9601a0

void png_default_read_data(long param_1,void *param_2,size_t param_3)

{
  size_t sVar1;
  
  if ((param_1 != 0) &&
     (sVar1 = fread(param_2,1,param_3,*(FILE **)(param_1 + 0x140)), sVar1 != param_3)) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Read Error");
  }
  return;
}


static lift_fn_register lift_reg_png_default_read_data(0x8601a0UL, (void *)static_cast<void (*)(long, void *, size_t)>(&png_default_read_data));
