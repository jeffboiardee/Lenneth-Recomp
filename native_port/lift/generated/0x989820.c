#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" undefined8 FUN_00986a94(long *param_1) LIFT_C_LABEL("FUN_00986a94");
extern "C" undefined8 FUN_0098755c(long *param_1) LIFT_C_LABEL("FUN_0098755c");
extern "C" undefined8 FUN_009890b8(long *param_1) LIFT_C_LABEL("FUN_009890b8");
// jinit_marker_reader @ 0x989820

void lift_c_jinit_marker_reader(long param_1) LIFT_C_LABEL("jinit_marker_reader");
void lift_c_jinit_marker_reader(long param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,0,0x108);
  *(undefined8 **)(param_1 + 0x268) = puVar1;
  *puVar1 = (undefined8)(lift_code_addr(LAB_00986d34));
  puVar1[1] = (undefined8)(lift_code_addr((const void *)FUN_0098755c));
  *(undefined4 *)(puVar1 + 0x16) = 0;
  puVar1[5] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[2] = (undefined8)(lift_code_addr((const void *)FUN_009890b8));
  puVar1[7] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[8] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[9] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[10] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0xb] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0xc] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0xd] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0xe] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0xf] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0x10] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0x11] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0x12] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0x13] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  puVar1[0x15] = (undefined8)(lift_code_addr((const void *)FUN_00986a94));
  *(undefined8 *)((long)puVar1 + 0xb4) = 0;
  *(undefined8 *)((long)puVar1 + 0xbc) = 0;
  *(undefined8 *)((long)puVar1 + 0xc4) = 0;
  *(undefined8 *)((long)puVar1 + 0xcc) = 0;
  *(undefined8 *)((long)puVar1 + 0xd4) = 0;
  *(undefined8 *)((long)puVar1 + 0xdc) = 0;
  *(undefined8 *)((long)puVar1 + 0xe4) = 0;
  *(undefined8 *)((long)puVar1 + 0xec) = 0;
  puVar1[6] = (undefined8)(lift_code_addr(LAB_0098916c));
  puVar1[0x14] = (undefined8)(lift_code_addr(LAB_0098916c));
  *(undefined8 *)(param_1 + 0x130) = 0;
  *(undefined4 *)(param_1 + 0xac) = 0;
  *(undefined4 *)(param_1 + 0x23c) = 0;
  *(undefined4 *)(puVar1 + 3) = 0;
  *(undefined4 *)((long)puVar1 + 0x1c) = 0;
  *(undefined4 *)((long)puVar1 + 0x24) = 0;
  puVar1[0x1f] = (undefined8)(0);
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_marker_reader_889820(0x889820UL, (void *)static_cast<void (*)(long)>(&lift_c_jinit_marker_reader));
