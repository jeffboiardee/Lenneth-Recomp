#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004e9fe4 @ 0x4e9fe4

void FUN_004e9fe4(long param_1) LIFT_C_LABEL("FUN_004e9fe4");
void FUN_004e9fe4(long param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)(param_1 + 0x30);
  if (*piVar2 == 0) {
    glActiveTexture(0x84c1);
    glGetError();
    glGenTextures(1,piVar2);
    if ((*piVar2 != 0) && (iVar1 = glGetError(), iVar1 == 0)) {
      glBindTexture(0xde1,*(undefined4 *)(param_1 + 0x30));
      glGetError();
      glTexParameteri(0xde1,0x2801,0x2600);
      glGetError();
      glTexParameteri(0xde1,0x2800,0x2600);
      glGetError();
      glTexParameteri(0xde1,0x2802,0x812f);
      glGetError();
      glTexParameteri(0xde1,0x2803,0x812f);
      glGetError();
      glTexImage2D(0xde1,0,0x1908,0x100,1,0,0x1908,0x1401,param_1 + 0x34);
      glGetError();
      return;
    }
    *piVar2 = 0;
  }
  return;
}


static lift_fn_register lift_reg_FUN_004e9fe4(0x3e9fe4UL, (void *)static_cast<void (*)(long)>(&FUN_004e9fe4));
