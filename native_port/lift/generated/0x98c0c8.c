#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c0c8 @ 0x98c0c8

void FUN_0098c0c8(long param_1,long param_2,undefined8 *param_3,long *param_4) LIFT_C_LABEL("FUN_0098c0c8");
void FUN_0098c0c8(long param_1,long param_2,undefined8 *param_3,long *param_4)

{
  size_t __n;
  long lVar1;
  void *pvVar2;
  void *pvVar3;
  byte bVar4;
  ulong *puVar5;
  int iVar6;
  uint uVar7;
  ulong *puVar8;
  void *__s;
  uint uVar9;
  byte *pbVar10;
  
  lVar1 = *(long *)(param_1 + 0x280) + (long)*(int *)(param_2 + 4);
  puVar5 = (ulong *)*param_4;
  bVar4 = *(byte *)(lVar1 + 0xf2);
  if (0 < *(int *)(param_1 + 0x1a4)) {
    uVar9 = (uint)*(byte *)(lVar1 + 0xe8);
    iVar6 = 0;
    __n = (long)(int)(uVar9 - 1) + 1;
    puVar8 = (ulong *)(puVar5);
    do {
      __s = (void *)*puVar8;
      pvVar2 = (void *)((long)__s + (ulong)*(uint *)(param_1 + 0x88));
      if (__s < pvVar2) {
        pbVar10 = (byte *)*param_3;
        if (uVar9 == 0) {
          do {
            if (pvVar2 <= __s) break;
          } while (__s < pvVar2);
        }
        else {
          do {
            pvVar3 = (void *)((long)__s + __n);
            memset(__s,(uint)*pbVar10,__n);
            __s = pvVar3;
            pbVar10 = (byte *)(pbVar10 + 1);
          } while (pvVar3 < pvVar2);
        }
      }
      uVar7 = (uint)bVar4;
      if (1 < uVar7) {
        jcopy_sample_rows((long)(puVar5),iVar6,(long)(puVar5),iVar6 + 1,bVar4 - 1,*(undefined4 *)(param_1 + 0x88));
      }
      iVar6 = iVar6 + uVar7;
      param_3 = param_3 + 1;
      puVar8 = (ulong *)(puVar8 + uVar7);
    } while (iVar6 < *(int *)(param_1 + 0x1a4));
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098c0c8(0x88c0c8UL, (void *)static_cast<void (*)(long, long, undefined8 *, long *)>(&FUN_0098c0c8));
