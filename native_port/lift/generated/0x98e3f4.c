#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098e070(long param_1) LIFT_C_LABEL("FUN_0098e070");
// FUN_0098e3f4 @ 0x98e3f4

void FUN_0098e3f4(long *param_1,int param_2) LIFT_C_LABEL("FUN_0098e3f4");
void FUN_0098e3f4(long *param_1,int param_2)

{
  int iVar1;
  size_t __n;
  bool bVar2;
  void *__s;
  undefined1 *puVar3;
  long lVar4;
  undefined4 uVar5;
  undefined8 *puVar6;
  undefined8 *puVar8;
  undefined8 *puVar7;
  long lVar9;
  
  lVar9 = param_1[0x52];
  puVar6 = (undefined8 *)(*(undefined8 **)(lVar9 + 0x30));
  if ((int)param_1[0xe] == 0) {
    if (param_2 == 0) {
      puVar3 = (undefined1 *)(lift_code_addr(LAB_0098f2c0));
      bVar2 = false;
      goto LAB_0098e480;
    }
  }
  else {
    bVar2 = true;
    *(undefined4 *)(param_1 + 0xe) = 2;
    if (param_2 == 0) {
      puVar3 = (undefined1 *)(lift_code_addr(LAB_0098f3c0));
LAB_0098e480:
      iVar1 = *(int *)((long)param_1 + 0x9c);
      *(undefined1 **)(lVar9 + 8) = puVar3;
      *(undefined1 **)(lVar9 + 0x10) = lift_code_addr(LAB_0098e3e0);
      if (iVar1 < 1) {
        lVar4 = *param_1;
        *(undefined4 *)(lVar4 + 0x2c) = 1;
        uVar5 = 0x3a;
LAB_0098e4e4:
        *(undefined4 *)(lVar4 + 0x28) = uVar5;
        lift_icall((void *)(*param_1), param_1);
        bVar2 = (int)param_1[0xe] == 2;
      }
      else if (0x100 < iVar1) {
        lVar4 = *param_1;
        *(undefined4 *)(lVar4 + 0x2c) = 0x100;
        uVar5 = 0x3b;
        goto LAB_0098e4e4;
      }
      if (bVar2) {
        __s = *(void **)(lVar9 + 0x40);
        __n = (ulong)((int)param_1[0x11] + 2) * 6;
        if (__s == (void *)0x0) {
          __s = (void *)lift_icall((void *)(param_1[1] + 8), param_1,1,__n);
          *(void **)(lVar9 + 0x40) = __s;
        }
        memset(__s,0,__n);
        if (*(long *)(lVar9 + 0x50) == 0) {
          FUN_0098e070((long)(param_1));
          *(undefined4 *)(lVar9 + 0x48) = 0;
        }
        else {
          *(undefined4 *)(lVar9 + 0x48) = 0;
        }
      }
      if (*(int *)(lVar9 + 0x38) == 0) {
        return;
      }
      goto LAB_0098e444;
    }
  }
  *(undefined1 **)(lVar9 + 8) = lift_code_addr(LAB_0098dfe8);
  *(undefined1 **)(lVar9 + 0x10) = lift_code_addr(LAB_0098f76c);
  *(undefined4 *)(lVar9 + 0x38) = 1;
LAB_0098e444:
  puVar7 = (undefined8 *)(puVar6);
  do {
    puVar8 = (undefined8 *)(puVar7 + 1);
    memset((void *)*puVar7,0,0x1000);
    puVar7 = (undefined8 *)(puVar8);
  } while (puVar8 != puVar6 + 0x20);
  *(undefined4 *)(lVar9 + 0x38) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_0098e3f4(0x88e3f4UL, (void *)static_cast<void (*)(long *, int)>(&FUN_0098e3f4));
