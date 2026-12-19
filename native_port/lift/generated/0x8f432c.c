#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_Stream_Free @ 0x8f432c

void FT_Stream_Free(long param_1,int param_2)

{
  undefined8 uVar1;
  
  if (param_1 != 0) {
    uVar1 = *(undefined8 *)(param_1 + 0x38);
    FT_Stream_Close();
    if (param_2 == 0) {
      ft_mem_free(uVar1,param_1);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_FT_Stream_Free(0x7f432cUL, (void *)static_cast<void (*)(long, int)>(&FT_Stream_Free));
