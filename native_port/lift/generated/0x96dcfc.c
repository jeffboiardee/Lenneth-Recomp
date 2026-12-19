#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_PLTE @ 0x96dcfc

void lift_c_png_set_PLTE(long param_1,long param_2,void *param_3,uint param_4) LIFT_C_LABEL("png_set_PLTE");
void lift_c_png_set_PLTE(long param_1,long param_2,void *param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  void *pvVar3;
  char *pcVar4;
  
  if (param_1 == 0) {
    return;
  }
  if (param_2 == 0) {
    return;
  }
  if (param_4 < 0x101) {
    if (((int)param_4 < 1) || (param_3 != (void *)0x0)) {
      if (param_4 != 0) {
        png_free_data(param_1,param_2,0x1000,0);
        pvVar3 = (void *)png_calloc(param_1,0x300);
        *(void **)(param_1 + 0x298) = pvVar3;
        pvVar3 = memcpy(pvVar3,param_3,(long)(int)param_4 * 3);
LAB_0096dd90:
        uVar1 = *(uint *)(param_2 + 0x11c);
        uVar2 = *(uint *)(param_2 + 8);
        *(void **)(param_2 + 0x18) = pvVar3;
        *(short *)(param_1 + 0x2a0) = (short)param_4;
        *(short *)(param_2 + 0x20) = (short)param_4;
        *(uint *)(param_2 + 0x11c) = uVar1 | 0x1000;
        *(uint *)(param_2 + 8) = uVar2 | 8;
        return;
      }
      if ((*(uint *)(param_1 + 0x450) & 1) != 0) {
        png_free_data(param_1,param_2,0x1000,0);
        pvVar3 = (void *)png_calloc(param_1,0x300);
        *(void **)(param_1 + 0x298) = pvVar3;
        goto LAB_0096dd90;
      }
    }
    pcVar4 = (char *)("Invalid palette");
  }
  else {
    pcVar4 = (char *)("Invalid palette length");
    if (*(char *)(param_2 + 0x25) != '\x03') {
      png_warning();
      return;
    }
  }
                    /* WARNING: Subroutine does not return */
  png_error(param_1,pcVar4);
}

static lift_fn_register lift_reg_lift_c_png_set_PLTE_86dcfc(0x86dcfcUL, (void *)static_cast<void (*)(long, long, void *, uint)>(&lift_c_png_set_PLTE));
