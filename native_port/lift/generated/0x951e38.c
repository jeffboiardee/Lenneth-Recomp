#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_sync_info @ 0x951e38

void lift_c_png_colorspace_sync_info(undefined8 param_1,long param_2) LIFT_C_LABEL("png_colorspace_sync_info");
void lift_c_png_colorspace_sync_info(undefined8 param_1,long param_2)

{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  
  uVar3 = *(ushort *)(param_2 + 0x7e);
  if ((short)uVar3 < 0) {
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffffe7fa;
    png_free_data(param_1,param_2,0x10,0xffffffff);
    return;
  }
  uVar2 = *(uint *)(param_2 + 8);
  if ((uVar3 >> 7 & 1) == 0) {
    uVar1 = uVar2 & 0xfffff7fb;
    if ((uVar3 & 2) != 0) {
      uVar1 = uVar2 & 0xfffff7ff | 4;
    }
    *(uint *)(param_2 + 8) = uVar1;
  }
  else {
    uVar1 = uVar2 & 0xfffffffb | 0x800;
    if ((uVar3 & 2) != 0) {
      uVar1 = uVar2 | 0x804;
    }
    *(uint *)(param_2 + 8) = uVar1;
  }
  if ((uVar3 & 1) == 0) {
    *(uint *)(param_2 + 8) = uVar1 & 0xfffffffe;
    return;
  }
  *(uint *)(param_2 + 8) = uVar1 | 1;
  return;
}

static lift_fn_register lift_reg_lift_c_png_colorspace_sync_info_851e38(0x851e38UL, (void *)static_cast<void (*)(undefined8, long)>(&lift_c_png_colorspace_sync_info));
