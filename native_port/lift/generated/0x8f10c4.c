#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_Lookup_Renderer @ 0x8f10c4

long FT_Lookup_Renderer(long param_1,int param_2,long *param_3)

{
  long lVar1;
  long lVar2;
  
  if (param_1 != 0) {
    lVar2 = *(long *)(param_1 + 0x118);
    if (param_3 != (long *)0x0) {
      if (*param_3 != 0) {
        lVar2 = *(long *)(*param_3 + 8);
      }
      *param_3 = 0;
    }
    for (; lVar2 != 0; lVar2 = *(long *)(lVar2 + 8)) {
      lVar1 = *(long *)(lVar2 + 0x10);
      if (*(int *)(lVar1 + 0x20) == param_2) {
        if (param_3 != (long *)0x0) {
          *param_3 = lVar2;
        }
        return lVar1;
      }
    }
  }
  return 0;
}


static lift_fn_register lift_reg_FT_Lookup_Renderer(0x7f10c4UL, (void *)static_cast<long (*)(long, int, long *)>(&FT_Lookup_Renderer));
