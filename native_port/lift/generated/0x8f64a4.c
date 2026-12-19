#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_List_Find @ 0x8f64a4

long FT_List_Find(long *param_1,long param_2)

{
  long lVar1;
  
  if ((param_1 == (long *)0x0) || (lVar1 = *param_1, lVar1 == 0)) {
    return 0;
  }
  do {
    if (*(long *)(lVar1 + 0x10) == param_2) {
      return lVar1;
    }
    lVar1 = *(long *)(lVar1 + 8);
  } while (lVar1 != 0);
  return 0;
}


static lift_fn_register lift_reg_FT_List_Find(0x7f64a4UL, (void *)static_cast<long (*)(long *, long)>(&FT_List_Find));
