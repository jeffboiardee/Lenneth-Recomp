#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_List_Remove @ 0x8f6670

void FT_List_Remove(long *param_1,long *param_2)

{
  long *plVar1;
  long lVar2;
  
  if ((param_1 != (long *)0x0) && (param_2 != (long *)0x0)) {
    lVar2 = *param_2;
    plVar1 = (long *)param_2[1];
    if (lVar2 == 0) {
      *param_1 = (long)plVar1;
    }
    else {
      *(long **)(lVar2 + 8) = plVar1;
    }
    if (plVar1 == (long *)0x0) {
      param_1[1] = lVar2;
      return;
    }
    *plVar1 = lVar2;
  }
  return;
}


static lift_fn_register lift_reg_FT_List_Remove(0x7f6670UL, (void *)static_cast<void (*)(long *, long *)>(&FT_List_Remove));
