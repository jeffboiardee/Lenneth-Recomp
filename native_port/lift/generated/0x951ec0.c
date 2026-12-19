#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_sync @ 0x951ec0

void lift_c_png_colorspace_sync(long param_1,long param_2) LIFT_C_LABEL("png_colorspace_sync");
void lift_c_png_colorspace_sync(long param_1,long param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 uVar8;
  
  if (param_2 == 0) {
    return;
  }
  uVar8 = *(undefined4 *)(param_1 + 0x558);
  *(undefined8 *)(param_2 + 0x74) = *(undefined8 *)(param_1 + 0x550);
  *(undefined4 *)(param_2 + 0x7c) = uVar8;
  uVar4 = *(undefined8 *)(param_1 + 0x518);
  uVar1 = *(undefined8 *)(param_1 + 0x520);
  uVar5 = *(undefined8 *)(param_1 + 0x528);
  uVar2 = *(undefined8 *)(param_1 + 0x530);
  uVar6 = *(undefined8 *)(param_1 + 0x538);
  uVar3 = *(undefined8 *)(param_1 + 0x540);
  uVar7 = *(undefined8 *)(param_1 + 0x548);
  *(undefined8 *)(param_2 + 0x34) = *(undefined8 *)(param_1 + 0x510);
  *(undefined8 *)(param_2 + 0x3c) = uVar4;
  *(undefined8 *)(param_2 + 0x44) = uVar1;
  *(undefined8 *)(param_2 + 0x4c) = uVar5;
  *(undefined8 *)(param_2 + 0x54) = uVar2;
  *(undefined8 *)(param_2 + 0x5c) = uVar6;
  *(undefined8 *)(param_2 + 100) = uVar3;
  *(undefined8 *)(param_2 + 0x6c) = uVar7;
  png_colorspace_sync_info();
  return;
}

static lift_fn_register lift_reg_lift_c_png_colorspace_sync_851ec0(0x851ec0UL, (void *)static_cast<void (*)(long, long)>(&lift_c_png_colorspace_sync));
