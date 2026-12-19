#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_009a1404(long *param_1) LIFT_C_LABEL("FUN_009a1404");
// jinit_huff_decoder @ 0x9a2cc4

void lift_c_jinit_huff_decoder(long param_1) LIFT_C_LABEL("jinit_huff_decoder");
void lift_c_jinit_huff_decoder(long param_1)

{
  undefined8 *puVar1;
  void *__s;
  int iVar2;
  
  puVar1 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x178);
  *(undefined8 **)(param_1 + 0x270) = puVar1;
  iVar2 = *(int *)(param_1 + 0x13c);
  *puVar1 = (undefined8)(lift_code_addr((const void *)FUN_009a1404));
  puVar1[2] = (undefined8)(lift_code_addr(LAB_0099f700));
  if (iVar2 == 0) {
    puVar1[0x12] = (undefined8)(0);
    puVar1[0x13] = (undefined8)(0);
    puVar1[0x14] = (undefined8)(0);
    puVar1[0x15] = (undefined8)(0);
    puVar1[0xe] = (undefined8)(0);
    puVar1[0xf] = (undefined8)(0);
    puVar1[0x10] = (undefined8)(0);
    puVar1[0x11] = (undefined8)(0);
    return;
  }
  __s = (void *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,
                           -(ulong)((*(uint *)(param_1 + 0x38) & 0x3ffffff) >> 0x19) &
                           0xfffffffc00000000 | (ulong)(*(uint *)(param_1 + 0x38) << 6) << 2);
  *(void **)(param_1 + 0xc0) = __s;
  if (0 < *(int *)(param_1 + 0x38)) {
    iVar2 = 0;
    do {
      iVar2 = iVar2 + 1;
      memset(__s,0xff,0x100);
      __s = (void *)((long)__s + 0x100);
    } while (iVar2 < *(int *)(param_1 + 0x38));
  }
  puVar1[10] = (undefined8)(0);
  puVar1[9] = (undefined8)(0);
  puVar1[0xc] = (undefined8)(0);
  puVar1[0xb] = (undefined8)(0);
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_huff_decoder_8a2cc4(0x8a2cc4UL, (void *)static_cast<void (*)(long)>(&lift_c_jinit_huff_decoder));
