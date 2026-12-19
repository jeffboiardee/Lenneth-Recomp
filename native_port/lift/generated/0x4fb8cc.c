#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCurrentByMsgId @ 0x4fb8cc

/* MessageAccess_setCurrentByMsgId(unsigned int) */

void __thiscall MessageAccess_setCurrentByMsgId(MessageAccess *self,uint param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  uint *puVar3;
  undefined1 *puVar4;
  int *piVar5;
  uint *puVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  uint uVar10;
  
  if (((unsigned char *)self)[0x24] == (unsigned char)0x0) {
    puVar3 = (uint *)(*(uint **)(((unsigned char *)self) + 0x18));
    if (puVar3 == (uint *)0x0) {
      lVar7 = 0;
      puVar6 = (uint *)0x4;
    }
    else {
      lVar7 = (ulong)(*puVar3 == 0xffeeccbb) * 4;
      puVar6 = (uint *)(puVar3 + (ulong)(*puVar3 == 0xffeeccbb) + 1);
    }
    uVar8 = (ulong)*(uint *)((long)puVar3 + lVar7) + 0x7fffffffc;
    uVar9 = uVar8 >> 3;
    if ((uVar8 >> 0x13 & 0xffff) == 0) {
      uVar10 = 0;
      do {
        uVar8 = uVar9 & 0xffffffff;
        do {
          uVar9 = uVar8;
          if ((uint)uVar9 <= uVar10) goto LAB_004fb9c4;
          uVar2 = (uVar10 - 1) + (uint)uVar9 >> 1;
          uVar8 = (ulong)uVar2;
        } while (param_1 < (void *)puVar6[uVar8 * 2]);
        uVar10 = uVar2 + 1;
      } while (puVar6[uVar8 * 2] < param_1);
      uVar9 = (ulong)*puVar3;
      if (puVar3 == (uint *)0x0) {
        lVar7 = 0;
      }
      else {
        uVar9 = (ulong)(*puVar3 == 0xffeeccbb);
        lVar7 = uVar9 * 4;
        uVar9 = (long)(puVar3 + uVar9) + (ulong)puVar3[uVar9];
      }
      puVar4 = (undefined1 *)(uVar9 + *(uint *)((long)puVar3 + uVar8 * 8 + lVar7 + 8));
    }
    else {
LAB_004fb9c4:
      puVar4 = (undefined1 *)0x0;
    }
  }
  else {
    piVar5 = (int *)(*(int **)(((unsigned char *)self) + 0x18));
    if (param_1 < (uint)piVar5[3]) {
      puVar4 = (undefined1 *)
               ((long)piVar5 +
               (ulong)*(ushort *)((long)piVar5 + (ulong)param_1 * 2 + (long)*piVar5 + 0x1c) +
               (ulong)(uint)piVar5[3] * 2 + (long)*piVar5 + 0x1c);
    }
    else {
      puVar4 = (undefined1 *)(&DAT_00a3a3e5);
    }
  }
  puVar1 = (undefined1 *)(&DAT_00a3a3e5);
  if (puVar4 != (undefined1 *)0x0) {
    puVar1 = (undefined1 *)(puVar4);
  }
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined1 **)(((unsigned char *)self) + 0x10) = puVar1;
  *(undefined1 **)self = puVar1;
  return;
}


static lift_fn_register lift_reg_MessageAccess_setCurrentByMsgId(0x3fb8ccUL, (void *)static_cast<void (*)(MessageAccess *, uint)>(&MessageAccess_setCurrentByMsgId));
