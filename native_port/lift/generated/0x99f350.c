#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_inverse_dct @ 0x99f350

void lift_c_jinit_inverse_dct(long param_1) LIFT_C_LABEL("jinit_inverse_dct");
void lift_c_jinit_inverse_dct(long param_1)

{
  int iVar1;
  undefined8 *puVar2;
  void *__s;
  long lVar3;
  int iVar4;
  
  iVar4 = 0;
  puVar2 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x80);
  iVar1 = *(int *)(param_1 + 0x38);
  *(undefined8 **)(param_1 + 0x278) = puVar2;
  *puVar2 = (undefined8)(lift_code_addr(LAB_0099e480));
  lVar3 = *(long *)(param_1 + 0x130);
  puVar2 = (undefined8 *)(puVar2 + 0xb);
  if (0 < iVar1) {
    do {
      iVar4 = iVar4 + 1;
      __s = (void *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x100);
      *(void **)(lVar3 + 0x58) = __s;
      memset(__s,0,0x100);
      *(undefined4 *)puVar2 = 0xffffffff;
      lVar3 = lVar3 + 0x60;
      puVar2 = (undefined8 *)((long)puVar2 + 4);
    } while (iVar4 < *(int *)(param_1 + 0x38));
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_inverse_dct_89f350(0x89f350UL, (void *)static_cast<void (*)(long)>(&lift_c_jinit_inverse_dct));
