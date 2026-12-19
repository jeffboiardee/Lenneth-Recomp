#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_as_unknown @ 0x951c88

undefined1 lift_c_png_handle_as_unknown(long param_1,void *param_2) LIFT_C_LABEL("png_handle_as_unknown");
undefined1 lift_c_png_handle_as_unknown(long param_1,void *param_2)

{
  int iVar1;
  void *pvVar2;
  void *__s2;
  void *pvVar3;
  
  if ((param_1 != 0) && (param_2 != (void *)0x0)) {
    if (*(int *)(param_1 + 0x43c) == 0) {
      return 0;
    }
    pvVar3 = *(void **)(param_1 + 0x440);
    pvVar2 = (void *)((long)pvVar3 + (ulong)(uint)(*(int *)(param_1 + 0x43c) * 5));
    do {
      __s2 = (void *)((long)pvVar2 + -5);
      iVar1 = memcmp(param_2,__s2,4);
      if (iVar1 == 0) {
        return *(undefined1 *)((long)pvVar2 + -1);
      }
      pvVar2 = __s2;
    } while (pvVar3 < __s2);
  }
  return 0;
}

static lift_fn_register lift_reg_lift_c_png_handle_as_unknown_851c88(0x851c88UL, (void *)static_cast<undefined1 (*)(long, void *)>(&lift_c_png_handle_as_unknown));
