#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetMessageToAscii @ 0x502884

/* Camp_GetMessageToAscii(MessageTable const*, int, char*) */

void Camp_GetMessageToAscii(MessageTable *param_1,int param_2,char *param_3)

{
  MessageTable *__src;
  uint uVar1;
  MessageTable *pMVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  uint uVar6;
  
  if (param_1 == (MessageTable *)0x0) {
    lVar3 = 0;
    pMVar2 = (MessageTable *)0x4;
  }
  else {
    lVar3 = (ulong)(*(int *)param_1 == -0x113345) * 4;
    pMVar2 = (MessageTable *)(((unsigned char *)param_1) + lVar3 + 4);
  }
  uVar5 = (ulong)*(uint *)(((unsigned char *)param_1) + lVar3) + 0x7fffffffc >> 3;
  if (((ulong)*(uint *)(((unsigned char *)param_1) + lVar3) + 0x7fffffffc >> 0x13 & 0xffff) == 0) {
    uVar6 = 0;
    do {
      uVar4 = uVar5 & 0xffffffff;
      do {
        uVar5 = uVar4;
        if ((uint)uVar5 <= uVar6) goto LAB_00502940;
        uVar1 = (uVar6 - 1) + (uint)uVar5 >> 1;
        uVar4 = (ulong)uVar1;
      } while ((uint)param_2 < *(uint *)(((unsigned char *)pMVar2) + uVar4 * 8));
      uVar6 = uVar1 + 1;
    } while (*(uint *)(((unsigned char *)pMVar2) + uVar4 * 8) < (uint)param_2);
    pMVar2 = (MessageTable *)(ulong)*(uint *)param_1;
    if (param_1 == (MessageTable *)0x0) {
      lVar3 = 0;
    }
    else {
      lVar3 = (ulong)(*(uint *)param_1 == 0xffeeccbb) * 4;
      pMVar2 = (MessageTable *)(((unsigned char *)param_1) + lVar3 + *(uint *)(((unsigned char *)param_1) + lVar3));
    }
    pMVar2 = (MessageTable *)(((unsigned char *)pMVar2) + *(uint *)(((unsigned char *)param_1) + uVar4 * 8 + lVar3 + 8));
  }
  else {
LAB_00502940:
    pMVar2 = (MessageTable *)0x0;
  }
  __src = (MessageTable *)&DAT_00a3a3e5;
  if (pMVar2 != (MessageTable *)0x0) {
    __src = (MessageTable *)(pMVar2);
  }
  strcpy(param_3,(char *)__src);
  *param_3 = '\0';
  return;
}


static lift_fn_register lift_reg_Camp_GetMessageToAscii(0x402884UL, (void *)static_cast<void (*)(MessageTable *, int, char *)>(&Camp_GetMessageToAscii));
