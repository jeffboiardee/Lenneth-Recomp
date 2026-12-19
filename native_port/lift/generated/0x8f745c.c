#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_List_Finalize @ 0x8f745c

void FT_List_Finalize(long *param_1,code *param_2,long param_3,undefined8 param_4)

{
  long lVar1;
  long lVar2;
  
  if ((param_1 != (long *)0x0) && (param_3 != 0)) {
    lVar1 = *param_1;
    if (lVar1 != 0) {
      if (param_2 == (void *)0x0) {
        do {
          lVar2 = *(long *)(lVar1 + 8);
          ft_mem_free(param_3,lVar1);
          if (lVar2 == 0) break;
          lVar1 = *(long *)(lVar2 + 8);
          ft_mem_free(param_3,lVar2);
        } while (lVar1 != 0);
      }
      else {
        do {
          lVar2 = *(long *)(lVar1 + 8);
          (*param_2)(param_3,*(undefined8 *)(lVar1 + 0x10),param_4);
          ft_mem_free(param_3,lVar1);
          lVar1 = lVar2;
        } while (lVar2 != 0);
      }
    }
    *param_1 = 0;
    param_1[1] = 0;
  }
  return;
}


static lift_fn_register lift_reg_FT_List_Finalize(0x7f745cUL, (void *)static_cast<void (*)(long *, code *, long, undefined8)>(&FT_List_Finalize));
