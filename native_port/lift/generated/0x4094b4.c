#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getLabelToFrame @ 0x4094b4

/* ss_Player_getLabelToFrame(char*) */

ulong __thiscall ss_Player_getLabelToFrame(Player *self,char *param_1)

{
  ushort *puVar1;
  char *__s;
  ulong uVar2;
  size_t __n;
  void *__s1;
  ushort uVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  ulong uVar7;
  uint uVar8;
  size_t sVar9;
  ulong uVar10;
  long lVar11;
  long lVar12;
  long lVar13;
    alignas(8) unsigned char frame_88[0x18];
  uint local_6c;
  long local_68;
  
  lVar6 = tpidr_el0;
  local_68 = *(long *)(lVar6 + 0x28);
  lVar11 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30);
  iVar4 = *(int *)(lVar11 + 0x10);
  if ((iVar4 == 0) || (*(short *)(lVar11 + 0x18) < 1)) {
    uVar10 = 0xffffffff;
  }
  else {
    lVar12 = 0;
    lVar13 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
    do {
      iVar5 = *(int *)(lVar13 + iVar4 + lVar12 * 4);
      if (iVar5 == 0) break;
      puVar1 = (ushort *)(lVar13 + iVar5);
      (*((ulong *)((char *)frame_88 + 0x8))) = 0;
      (*((void **)((char *)frame_88 + 0x10))) = (void *)0x0;
      (*((ulong *)((char *)frame_88 + 0x0))) = 0;
      uVar3 = puVar1[2];
      uVar10 = (ulong)uVar3;
      __s = (char *)(lVar13 + ((long)(int)((uint)puVar1[1] << 0x10) | (ulong)*puVar1));
      sVar9 = strlen(__s);
                    /* try { // try from 00409558 to 00409563 has its CatchHandler @ 00409648 */
      lift_string_assign((lift_string *)
             ((ulong *)((char *)frame_88 + 0x0)),__s,sVar9);
      local_6c = (uint)(ulong)uVar3;
      sVar9 = strlen(param_1);
      uVar7 = (*((ulong *)((char *)frame_88 + 0x0)));
      uVar2 = (*((ulong *)((char *)frame_88 + 0x0))) >> 1 & 0x7f;
      if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
        uVar2 = (*((ulong *)((char *)frame_88 + 0x8)));
      }
      if (sVar9 == 0xffffffffffffffff) {
                    /* try { // try from 00409638 to 0040963f has its CatchHandler @ 00409644 */
        FUN_003ea158("basic_string");
        goto LAB_00409640;
      }
      __n = sVar9;
      if (uVar2 <= sVar9) {
        __n = uVar2;
      }
      if (__n == 0) {
LAB_004095c8:
        uVar8 = (uint)(sVar9 < uVar2);
        if (uVar2 < sVar9) {
          uVar8 = 0xffffffff;
        }
      }
      else {
        __s1 = (void *)((ulong)((ulong *)((char *)frame_88 + 0x0)) | 1);
        if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
          __s1 = (*((void **)((char *)frame_88 + 0x10)));
        }
        uVar8 = (decltype(uVar8))memcmp(__s1,param_1,__n);
        if (uVar8 == 0) goto LAB_004095c8;
      }
      if ((uVar7 & 1) != 0) {
        lift_delete((*((void **)((char *)frame_88 + 0x10))));
      }
      if (uVar8 == 0) goto LAB_00409604;
      lVar12 = lVar12 + 1;
    } while (lVar12 < *(short *)(lVar11 + 0x18));
    uVar10 = 0xffffffff;
  }
LAB_00409604:
  if (*(long *)(lVar6 + 0x28) == local_68) {
    return uVar10;
  }
LAB_00409640:
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


static lift_fn_register lift_reg_ss_Player_getLabelToFrame(0x3094b4UL, (void *)static_cast<ulong (*)(Player *, char *)>(&ss_Player_getLabelToFrame));
