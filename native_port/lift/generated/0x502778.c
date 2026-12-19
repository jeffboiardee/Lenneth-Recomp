#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetMessageToAscii @ 0x502778

/* Camp_GetMessageToAscii(int, char*) */

void Camp_GetMessageToAscii(int param_1,char *param_2)

{
  char *__src;
  uint uVar1;
  uint *puVar2;
  char *pcVar3;
  uint *puVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  uint uVar8;
  
  puVar2 = (uint *)(*(uint **)lift_load(&PTR_pMessageHead_00bc1518, 0, 8));
  if (puVar2 == (uint *)0x0) {
    lVar5 = 0;
    puVar4 = (uint *)0x4;
  }
  else {
    lVar5 = (ulong)(*puVar2 == 0xffeeccbb) * 4;
    puVar4 = (uint *)(puVar2 + (ulong)(*puVar2 == 0xffeeccbb) + 1);
  }
  uVar6 = (ulong)*(uint *)((long)puVar2 + lVar5) + 0x7fffffffc;
  uVar7 = uVar6 >> 3;
  if ((uVar6 >> 0x13 & 0xffff) == 0) {
    uVar8 = 0;
    do {
      uVar6 = uVar7 & 0xffffffff;
      do {
        uVar7 = uVar6;
        if ((uint)uVar7 <= uVar8) goto LAB_00502840;
        uVar1 = (uVar8 - 1) + (uint)uVar7 >> 1;
        uVar6 = (ulong)uVar1;
      } while ((uint)param_1 < (void *)puVar4[uVar6 * 2]);
      uVar8 = uVar1 + 1;
    } while (puVar4[uVar6 * 2] < (uint)param_1);
    uVar7 = (ulong)*puVar2;
    if (puVar2 == (uint *)0x0) {
      lVar5 = 0;
    }
    else {
      uVar7 = (ulong)(*puVar2 == 0xffeeccbb);
      lVar5 = uVar7 * 4;
      uVar7 = (long)(puVar2 + uVar7) + (ulong)puVar2[uVar7];
    }
    pcVar3 = (char *)(uVar7 + *(uint *)((long)puVar2 + uVar6 * 8 + lVar5 + 8));
  }
  else {
LAB_00502840:
    pcVar3 = (char *)0x0;
  }
  __src = (char *)("");
  if (pcVar3 != (char *)0x0) {
    __src = (char *)(pcVar3);
  }
  strcpy(param_2,__src);
  *param_2 = '\0';
  return;
}


static lift_fn_register lift_reg_Camp_GetMessageToAscii(0x402778UL, (void *)static_cast<void (*)(int, char *)>(&Camp_GetMessageToAscii));
