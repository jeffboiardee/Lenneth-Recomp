#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_arith_decoder @ 0x99b920

void lift_c_jinit_arith_decoder(long param_1) LIFT_C_LABEL("jinit_arith_decoder");
void lift_c_jinit_arith_decoder(long param_1)

{
  undefined8 *puVar1;
  void *__s;
  int iVar2;
  
  puVar1 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x158);
  *(undefined8 **)(param_1 + 0x270) = puVar1;
  *puVar1 = (undefined8)(lift_code_addr(LAB_0099a688));
  puVar1[2] = (undefined8)(lift_code_addr(LAB_0099a684));
  puVar1[10] = (undefined8)(0);
  puVar1[0xb] = (undefined8)(0);
  puVar1[0xc] = (undefined8)(0);
  puVar1[0xd] = (undefined8)(0);
  puVar1[0xe] = (undefined8)(0);
  puVar1[0xf] = (undefined8)(0);
  puVar1[0x10] = (undefined8)(0);
  puVar1[0x11] = (undefined8)(0);
  puVar1[0x12] = (undefined8)(0);
  puVar1[0x13] = (undefined8)(0);
  puVar1[0x14] = (undefined8)(0);
  puVar1[0x15] = (undefined8)(0);
  puVar1[0x16] = (undefined8)(0);
  puVar1[0x17] = (undefined8)(0);
  puVar1[0x18] = (undefined8)(0);
  puVar1[0x19] = (undefined8)(0);
  puVar1[0x1a] = (undefined8)(0);
  puVar1[0x1b] = (undefined8)(0);
  puVar1[0x1c] = (undefined8)(0);
  puVar1[0x1d] = (undefined8)(0);
  puVar1[0x1e] = (undefined8)(0);
  puVar1[0x1f] = (undefined8)(0);
  puVar1[0x20] = (undefined8)(0);
  puVar1[0x21] = (undefined8)(0);
  puVar1[0x22] = (undefined8)(0);
  puVar1[0x23] = (undefined8)(0);
  puVar1[0x24] = (undefined8)(0);
  puVar1[0x25] = (undefined8)(0);
  puVar1[0x26] = (undefined8)(0);
  puVar1[0x27] = (undefined8)(0);
  puVar1[0x28] = (undefined8)(0);
  puVar1[0x29] = (undefined8)(0);
  *(undefined1 *)(puVar1 + 0x2a) = 0x71;
  if (*(int *)(param_1 + 0x13c) != 0) {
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
      return;
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_arith_decoder_89b920(0x89b920UL, (void *)static_cast<void (*)(long)>(&lift_c_jinit_arith_decoder));
