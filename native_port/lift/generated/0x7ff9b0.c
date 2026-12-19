#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long lift_string_insert(...);
// enumerateChildren @ 0x7ff9b0

/* cocos2d_Node_enumerateChildren(lift_string const&, std::function<bool (cocos2d::Node*)>) const */

void __thiscall cocos2d_Node_enumerateChildren(Node *self,byte *param_1,long *param_3)

{
  byte bVar1;
  long lVar2;
  bool bVar3;
  long *plVar4;
  code *pcVar5;
  ulong uVar6;
  byte *pbVar7;
  undefined1 *puVar8;
  ulong uVar9;
  undefined1 *__dest;
  int iVar10;
  ulong uVar11;
  ulong uVar12;
  ulong uVar13;
  ulong local_100;
  ulong uStack_f8;
  undefined1 *local_f0;
    alignas(8) unsigned char frame_e8[0x18];
  long alStack_d0 [4];
  long *local_b0;
  long alStack_a0 [4];
  long *local_80;
  long local_70;
  
  lVar2 = tpidr_el0;
  local_70 = *(long *)(lVar2 + 0x28);
  bVar1 = *param_1;
  uVar9 = (ulong)(bVar1 >> 1);
  if ((bVar1 & 1) != 0) {
    uVar9 = *(ulong *)(param_1 + 8);
  }
  uVar12 = uVar9;
  if (uVar9 < 2 || uVar9 - 2 == 0) {
    bVar3 = false;
    uVar13 = 0;
    iVar10 = 0;
  }
  else {
    pbVar7 = (byte *)(*(byte **)(param_1 + 0x10));
    if ((bVar1 & 1) == 0) {
      pbVar7 = (byte *)(param_1 + 1);
    }
    if (*pbVar7 == 0x2f) {
      uVar11 = (ulong)(pbVar7[1] == 0x2f);
      uVar13 = uVar11 << 1;
      uVar12 = uVar9 - 2;
      if (pbVar7[1] != 0x2f) {
        uVar12 = uVar9;
      }
      uVar6 = uVar12;
      if (3 < uVar9) goto LAB_007ffa70;
LAB_007ffaa8:
      iVar10 = (int)uVar11;
      bVar3 = false;
    }
    else {
      uVar13 = 0;
      uVar11 = 0;
      uVar6 = uVar9;
      if (uVar9 < 4) goto LAB_007ffaa8;
LAB_007ffa70:
      iVar10 = (int)uVar11;
      uVar12 = uVar6;
      if ((pbVar7[uVar9 - 3] != 0x2f) || (pbVar7[uVar9 - 2] != 0x2e)) goto LAB_007ffaa8;
      bVar3 = pbVar7[uVar9 - 1] == 0x2e;
      uVar12 = uVar6 - 3;
      if (!bVar3) {
        uVar12 = uVar6;
      }
    }
    (*((ulong *)((char *)frame_e8 + 0x8))) = 0;
    (*((undefined1 **)((char *)frame_e8 + 0x10))) = (undefined1 *)0x0;
    (*((ulong *)((char *)frame_e8 + 0x0))) = 0;
    if (uVar9 < uVar13) {
      FUN_003ea158("basic_string");
      goto LAB_007ffd60;
    }
  }
  (*((undefined1 **)((char *)frame_e8 + 0x10))) = (undefined1 *)0x0;
  (*((ulong *)((char *)frame_e8 + 0x8))) = 0;
  (*((ulong *)((char *)frame_e8 + 0x0))) = 0;
  pbVar7 = (byte *)(*(byte **)(param_1 + 0x10));
  if ((bVar1 & 1) == 0) {
    pbVar7 = (byte *)(param_1 + 1);
  }
  uVar6 = uVar9 - uVar13;
  if (uVar12 <= uVar9 - uVar13) {
    uVar6 = uVar12;
  }
  if (0xffffffffffffffef < uVar6) {
                    /* WARNING: Subroutine does not return */
    lift_unreachable();
  }
  if (uVar6 < 0x17) {
    puVar8 = (undefined1 *)((ulong)((ulong *)((char *)frame_e8 + 0x0)) | 1);
    (*((ulong *)((char *)frame_e8 + 0x0))) = (ulong)(byte)((int)uVar6 << 1);
    if (uVar6 != 0) goto LAB_007ffb28;
    *puVar8 = 0;
  }
  else {
    uVar9 = uVar6 + 0x10 & 0xfffffffffffffff0;
    puVar8 = (undefined1 *)(lift_new(uVar9));
    (*((ulong *)((char *)frame_e8 + 0x0))) = uVar9 | 1;
    (*((ulong *)((char *)frame_e8 + 0x8))) = uVar6;
    (*((undefined1 **)((char *)frame_e8 + 0x10))) = puVar8;
LAB_007ffb28:
    memcpy(puVar8,pbVar7 + uVar13,uVar6);
    puVar8[uVar6] = 0;
  }
  if (bVar3) {
                    /* try { // try from 007ffb40 to 007ffb77 has its CatchHandler @ 007ffe00 */
    lift_string_insert((lift_string *)
           ((ulong *)((char *)frame_e8 + 0x0)),0,"[[:alnum:]]+/",0xd);
  }
  puVar8 = (*((undefined1 **)((char *)frame_e8 + 0x10)));
  uVar9 = (*((ulong *)((char *)frame_e8 + 0x8)));
  if (iVar10 != 0) {
    plVar4 = (long *)param_3[4];
    if (plVar4 == (long *)0x0) {
      local_80 = (long *)0x0;
    }
    else if (param_3 == plVar4) {
      local_80 = (long *)(alStack_a0);
                    /* try { // try from 007ffc50 to 007ffc57 has its CatchHandler @ 007ffe00 */
      lift_icall((void *)(*plVar4 + 0x18), plVar4,alStack_a0);
    }
    else {
      local_80 = (long *)lift_icall((void *)(*plVar4 + 0x10), (void *)plVar4);
    }
                    /* try { // try from 007ffc58 to 007ffc6f has its CatchHandler @ 007ffdc4 */
    cocos2d_Node_doEnumerateRecursive(self,self,((ulong *)((char *)frame_e8 + 0x0)),alStack_a0);
    if (alStack_a0 == local_80) {
      pcVar5 = (code *)(*(void **)(*local_80 + 0x20));
    }
    else {
      if (local_80 == (long *)0x0) goto joined_r0x007ffd0c;
      pcVar5 = (code *)(*(void **)(*local_80 + 0x28));
    }
    lift_fcall((unsigned long)((unsigned long)pcVar5));
    goto joined_r0x007ffd0c;
  }
  uStack_f8 = 0;
  local_f0 = (undefined1 *)0x0;
  local_100 = 0;
  if (((*((ulong *)((char *)frame_e8 + 0x0))) & 1) == 0) {
    local_f0 = (*((undefined1 **)((char *)frame_e8 + 0x10)));
    uStack_f8 = (*((ulong *)((char *)frame_e8 + 0x8)));
    local_100 = (*((ulong *)((char *)frame_e8 + 0x0)));
    plVar4 = (long *)param_3[4];
    if (plVar4 != (long *)0x0) goto LAB_007ffba8;
LAB_007ffc38:
    local_b0 = (long *)0x0;
  }
  else {
    if (0xffffffffffffffef < (*((ulong *)((char *)frame_e8 + 0x8)))) {
LAB_007ffd60:
                    /* try { // try from 007ffd60 to 007ffd67 has its CatchHandler @ 007ffe00 */
                    /* WARNING: Subroutine does not return */
      lift_unreachable();
    }
    if ((*((ulong *)((char *)frame_e8 + 0x8))) < 0x17) {
      __dest = (undefined1 *)((ulong)&local_100 | 1);
      local_100 = (ulong)(byte)((int)(*((ulong *)((char *)frame_e8 + 0x8))) << 1);
      if ((*((ulong *)((char *)frame_e8 + 0x8))) != 0) goto LAB_007ffc1c;
    }
    else {
      uVar12 = (*((ulong *)((char *)frame_e8 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 007ffc04 to 007ffc0b has its CatchHandler @ 007ffe00 */
      __dest = (undefined1 *)(lift_new(uVar12));
      local_100 = uVar12 | 1;
      uStack_f8 = uVar9;
      local_f0 = (undefined1 *)(__dest);
LAB_007ffc1c:
      memcpy(__dest,puVar8,uVar9);
    }
    __dest[uVar9] = 0;
    plVar4 = (long *)param_3[4];
    if (plVar4 == (long *)0x0) goto LAB_007ffc38;
LAB_007ffba8:
    if (param_3 == plVar4) {
      local_b0 = (long *)(alStack_d0);
                    /* try { // try from 007ffcb4 to 007ffcbb has its CatchHandler @ 007ffd68 */
      lift_icall((void *)(*plVar4 + 0x18), plVar4,alStack_d0);
    }
    else {
                    /* try { // try from 007ffbb8 to 007ffbbb has its CatchHandler @ 007ffd68 */
      local_b0 = (long *)lift_icall((void *)(*plVar4 + 0x10), (void *)plVar4);
    }
  }
                    /* try { // try from 007ffcbc to 007ffccf has its CatchHandler @ 007ffd78 */
  cocos2d_Node_doEnumerate(self,&local_100,alStack_d0);
  if (alStack_d0 == local_b0) {
    pcVar5 = (code *)(*(void **)(*local_b0 + 0x20));
LAB_007ffcf4:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_b0 != (long *)0x0) {
    pcVar5 = (code *)(*(void **)(*local_b0 + 0x28));
    goto LAB_007ffcf4;
  }
  if ((local_100 & 1) != 0) {
    lift_delete(local_f0);
  }
joined_r0x007ffd0c:
  if (((*((ulong *)((char *)frame_e8 + 0x0))) & 1) != 0) {
    lift_delete((*((undefined1 **)((char *)frame_e8 + 0x10))));
  }
  if (*(long *)(lVar2 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_enumerateChildren(0x6ff9b0UL, (void *)static_cast<void (*)(Node *, byte *, long *)>(&cocos2d_Node_enumerateChildren));
