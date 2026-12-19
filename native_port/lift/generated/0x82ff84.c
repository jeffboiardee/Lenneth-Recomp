#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0082ff84 @ 0x82ff84

void FUN_0082ff84(undefined8 param_1,void *param_2,size_t param_3) LIFT_C_LABEL("FUN_0082ff84");
void FUN_0082ff84(undefined8 param_1,void *param_2,size_t param_3)

{
  long *plVar1;
  
  plVar1 = (long *)png_get_io_ptr();
  if (plVar1[1] < (long)((int)(intptr_t)plVar1[2] + (int)param_3)) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"pngReaderCallback failed");
  }
  memcpy(param_2,(void *)(*plVar1 + (long)(int)(intptr_t)plVar1[2]),param_3);
  *(int *)(plVar1 + 2) = (int)(intptr_t)plVar1[2] + (int)param_3;
  return;
}


static lift_fn_register lift_reg_FUN_0082ff84(0x72ff84UL, (void *)static_cast<void (*)(undefined8, void *, size_t)>(&FUN_0082ff84));
