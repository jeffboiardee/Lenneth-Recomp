#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_hIST @ 0x96d53c

void lift_c_png_set_hIST(long param_1,long param_2,void *param_3) LIFT_C_LABEL("png_set_hIST");
void lift_c_png_set_hIST(long param_1,long param_2,void *param_3)

{
  void *__dest;
  
  if ((param_1 != 0) && (param_2 != 0)) {
    if (0xff < (ushort)(*(short *)(param_2 + 0x20) - 1U)) {
      png_warning(param_1,"Invalid palette size, hIST allocation skipped");
      return;
    }
    png_free_data(param_1,param_2,8,0);
    __dest = (void *)png_malloc_warn(param_1,0x200);
    *(void **)(param_2 + 0xf0) = __dest;
    if (__dest == (void *)0x0) {
      png_warning(param_1,"Insufficient memory for hIST chunk data");
      return;
    }
    *(uint *)(param_2 + 0x11c) = *(uint *)(param_2 + 0x11c) | 8;
    if (*(ushort *)(param_2 + 0x20) != 0) {
      memcpy(__dest,param_3,((ulong)(*(ushort *)(param_2 + 0x20) - 1) + 1) * 2);
    }
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x40;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_hIST_86d53c(0x86d53cUL, (void *)static_cast<void (*)(long, long, void *)>(&lift_c_png_set_hIST));
