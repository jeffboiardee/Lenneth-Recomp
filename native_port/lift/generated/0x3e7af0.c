#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetSelecterString @ 0x3e7af0

/* CSprSSBP_StInfoSSAE_SetSelecterString(int, char const*, ...) */

void CSprSSBP_StInfoSSAE_SetSelecterString(int param_1,char *param_2,...)

{
  long *plVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  ulong uVar8;
  uint uVar9;
  char *in_x2;
  undefined8 in_x3;
  undefined8 in_x4;
  undefined8 in_x5;
  undefined8 in_x6;
  undefined8 in_x7;
  long lVar10;
  int iVar11;
  long lVar12;
  int iVar13;
  float fVar14;
  float fVar15;
  undefined1 auStack_4c0 [8];
  undefined8 local_4b8;
  undefined8 uStack_4b0;
  undefined8 local_4a8;
  undefined8 uStack_4a0;
  undefined8 local_498;
  undefined1 *local_470;
  undefined1 *puStack_468;
  undefined1 *puStack_460;
  undefined8 uStack_458;
  char acStack_448 [1024];
  long local_48;
  
  uVar8 = (ulong)(uint)param_1;
  lVar7 = tpidr_el0;
  local_48 = *(long *)(lVar7 + 0x28);
  uVar9 = (uint)param_2;
  local_4b8 = in_x3;
  uStack_4b0 = in_x4;
  local_4a8 = in_x5;
  uStack_4a0 = in_x6;
  local_498 = in_x7;
  if ((uVar9 < *(uint *)(uVar8 + 0x30d0)) &&
     (lVar10 = uVar8 + (long)(int)uVar9 * 0x50, *(long *)(lVar10 + 0x8d8) != 0)) {
    puStack_460 = (undefined1 *)(auStack_4c0);
    puStack_468 = (undefined1 *)(auStack_4c0 + 0x30);
    plVar1 = (long *)(lVar10 + 0x8d8);
    uStack_458 = 0xffffff80ffffffd8;
    local_470 = (undefined1 *)register0x00000008;
    vsnprintf(acStack_448,0x400,in_x2,&local_470);
    FLabel_setString((char *)*plVar1,acStack_448);
    lVar10 = *plVar1;
    lVar12 = uVar8 + (long)(int)uVar9 * 0x50;
    iVar5 = *(int *)(lVar12 + 0x914);
    fVar14 = *(float *)(lVar10 + 0x60);
    fVar15 = *(float *)(lVar10 + 100);
    iVar6 = *(int *)(lVar12 + 0x918);
    *(undefined2 *)(uVar8 + 5) = 0x101;
    iVar11 = (int)fVar14;
    iVar13 = (int)fVar15;
    iVar2 = iVar11;
    if (iVar11 < 0) {
      iVar2 = iVar11 + 1;
    }
    iVar3 = iVar13;
    if (iVar13 < 0) {
      iVar3 = iVar13 + 1;
    }
    iVar4 = iVar2 >> 1;
    if (iVar5 != 1) {
      iVar4 = iVar11;
    }
    iVar11 = iVar3 >> 1;
    if (iVar6 != 1) {
      iVar11 = iVar13;
    }
    iVar13 = 0;
    if (iVar5 != 2) {
      iVar13 = iVar4;
    }
    iVar4 = 0;
    if (iVar6 != 2) {
      iVar4 = iVar11;
    }
    *(float *)(uVar8 + 0x70) = (float)-((iVar2 >> 1) * iVar5);
    *(float *)(uVar8 + 0x74) = (float)-((iVar3 >> 1) * iVar6);
    *(float *)(uVar8 + 0x7c) = (float)iVar13;
    *(float *)(uVar8 + 0x80) = (float)iVar4;
    *(undefined4 *)(uVar8 + 8) = 0;
  }
  if (*(long *)(lVar7 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


