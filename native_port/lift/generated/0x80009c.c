#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040ea94(void);
long FUN_00800510(...);
// doEnumerate @ 0x80009c

/* cocos2d_Node_doEnumerate(lift_string, std::function<bool (cocos2d::Node*)>) const */

undefined8 __thiscall cocos2d_Node_doEnumerate(Node *self,void *param_2,long *param_3)

{
  ulong *puVar1;
  char cVar2;
  bool bVar3;
  long lVar4;
  void *pvVar5;
  long *plVar6;
  size_t sVar7;
  ulong uVar8;
  code *pcVar9;
  long lVar10;
  ulong uVar11;
  undefined8 uVar12;
  void *pbVar13;
  bool bVar14;
  undefined1 *__dest;
  ulong *puVar15;
  ulong uVar16;
    alignas(8) unsigned char frame_118[0x18];
  ulong local_100;
  ulong uStack_f8;
  undefined1 *local_f0;
  long *local_d0;
    alignas(8) unsigned char frame_c0[0x18];
  long alStack_a0 [4];
  long *local_80;
  long local_70;
  
  lVar4 = tpidr_el0;
  local_70 = *(long *)(lVar4 + 0x28);
  if (((byte)*(byte *)param_2 & 1) == 0) {
    pbVar13 = (void *)((char *)param_2 + 1);
    sVar7 = (size_t)((byte)*(byte *)param_2 >> 1);
    if (sVar7 != 0) goto LAB_008000e8;
LAB_0080010c:
    uVar8 = 0xffffffffffffffff;
  }
  else {
    sVar7 = *(size_t *)((char *)param_2 + 8);
    pbVar13 = (void *)(*(void **)((char *)param_2 + 0x10));
    if (sVar7 == 0) goto LAB_0080010c;
LAB_008000e8:
    pvVar5 = memchr(pbVar13,0x2f,sVar7);
    uVar8 = (long)pvVar5 - (long)pbVar13;
    if (pvVar5 == (void *)0x0) {
      uVar8 = 0xffffffffffffffff;
    }
  }
  lift_string_basic_string((lift_string *)
               ((ulong *)((char *)frame_c0 + 0x0)),param_2);
  if (uVar8 == 0xffffffffffffffff) {
    bVar14 = false;
    goto LAB_0080024c;
  }
  uStack_f8 = 0;
  local_f0 = (undefined1 *)0x0;
  local_100 = 0;
  pbVar13 = (void *)(*(void **)((char *)param_2 + 0x10));
  uVar11 = (ulong)((byte)*(byte *)param_2 >> 1);
  if (((byte)*(byte *)param_2 & 1) == 0) {
    pbVar13 = (void *)((char *)param_2 + 1);
  }
  else {
    uVar11 = *(ulong *)((char *)param_2 + 8);
  }
  if (uVar8 <= uVar11) {
    uVar11 = uVar8;
  }
  if (0xffffffffffffffef < uVar11) {
                    /* try { // try from 00800414 to 0080041b has its CatchHandler @ 00800420 */
                    /* WARNING: Subroutine does not return */
    lift_unreachable();
  }
  if (uVar11 < 0x17) {
    __dest = (undefined1 *)((ulong)&local_100 | 1);
    local_100 = (ulong)(byte)((int)uVar11 << 1);
    if (uVar11 != 0) goto LAB_0080019c;
  }
  else {
    uVar16 = uVar11 + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 00800184 to 0080018b has its CatchHandler @ 00800420 */
    __dest = (undefined1 *)(lift_new(uVar16));
    local_100 = uVar16 | 1;
    uStack_f8 = uVar11;
    local_f0 = (undefined1 *)(__dest);
LAB_0080019c:
    memcpy(__dest,pbVar13,uVar11);
  }
  __dest[uVar11] = 0;
  if (((*((ulong *)((char *)frame_c0 + 0x0))) & 1) != 0) {
    *(*((undefined1 **)((char *)frame_c0 + 0x10))) = 0;
    (*((ulong *)((char *)frame_c0 + 0x8))) = 0;
    if (((*((ulong *)((char *)frame_c0 + 0x0))) & 1) != 0) {
      lift_delete((*((undefined1 **)((char *)frame_c0 + 0x10))));
    }
  }
  (*((ulong *)((char *)frame_c0 + 0x8))) = uStack_f8;
  (*((ulong *)((char *)frame_c0 + 0x0))) = local_100;
  (*((undefined1 **)((char *)frame_c0 + 0x10))) = local_f0;
  if (((byte)*(byte *)param_2 & 1) == 0) {
    pbVar13 = (void *)((char *)param_2 + 1);
    uVar11 = (ulong)((byte)*(byte *)param_2 >> 1);
  }
  else {
    uVar11 = *(ulong *)((char *)param_2 + 8);
    pbVar13 = (void *)(*(void **)((char *)param_2 + 0x10));
  }
  uVar16 = uVar11;
  if (uVar8 + 1 <= uVar11) {
    uVar16 = uVar8 + 1;
  }
  sVar7 = uVar11 - uVar16;
  if (sVar7 != 0) {
    memmove(pbVar13,(char *)pbVar13 + uVar16,sVar7);
  }
  if (((byte)*(byte *)param_2 & 1) == 0) {
    *param_2 = SUB41((int)sVar7 << 1,0);
  }
  else {
    *(size_t *)((char *)param_2 + 8) = sVar7;
  }
  pbVar13[sVar7] = (unsigned char)0x0;
  bVar14 = true;
LAB_0080024c:
                    /* try { // try from 00800254 to 0080025b has its CatchHandler @ 00800424 */
  plVar6 = (long *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x238), self);
  puVar15 = (ulong *)*plVar6;
  puVar1 = (ulong *)plVar6[1];
  if (puVar15 != puVar1) {
    do {
      uVar8 = *puVar15;
                    /* try { // try from 00800284 to 00800293 has its CatchHandler @ 008004a4 */
      std::basic_regex<char,std::regex_traits<char>>::
      basic_regex<std::char_traits<char>,std::allocator<char>>
                ((basic_regex<char,std::regex_traits<char>> *)&local_100,((ulong *)((char *)frame_c0 + 0x0)),0);
                    /* try { // try from 00800298 to 008002a3 has its CatchHandler @ 008004c0 */
      uVar8 = (decltype(uVar8))FUN_00800510(uVar8 + 400,&local_100,0);
      if (local_d0 != (long *)0x0) {
        plVar6 = (long *)(local_d0 + 1);
        do {
          lVar10 = *plVar6;
          cVar2 = '\x01';
          bVar3 = (bool)ExclusiveMonitorPass(plVar6,0x10);
          if (bVar3) {
            *plVar6 = lVar10 + -1;
            cVar2 = ExclusiveMonitorsStatus();
          }
        } while (cVar2 != '\0');
        if (lVar10 == 0) {
          lift_icall((void *)(*local_d0 + 0x10), local_d0);
          std::__shared_weak_count::__release_weak();
        }
      }
      std::((locale *)&local_100)->~locale();
      if ((uVar8 & 1) != 0) {
        uVar8 = *puVar15;
        if (bVar14) {
                    /* try { // try from 008002f4 to 008002ff has its CatchHandler @ 008004a0 */
          lift_string_basic_string(((lift_string *)frame_118),param_2);
          plVar6 = (long *)param_3[4];
          if (plVar6 == (long *)0x0) {
            local_80 = (long *)0x0;
          }
          else if (param_3 == plVar6) {
                    /* try { // try from 0080035c to 00800363 has its CatchHandler @ 00800428 */
            local_80 = (long *)(alStack_a0);
            lift_icall((void *)(*plVar6 + 0x18), plVar6,alStack_a0);
          }
          else {
                    /* try { // try from 00800318 to 0080031b has its CatchHandler @ 00800428 */
            local_80 = (long *)lift_icall((void *)(*plVar6 + 0x10), (void *)plVar6);
          }
                    /* try { // try from 00800364 to 00800373 has its CatchHandler @ 00800438 */
          uVar8 = (decltype(uVar8))cocos2d_Node_doEnumerate((Node *)uVar8,((lift_string *)frame_118),alStack_a0);
          if (alStack_a0 == local_80) {
            pcVar9 = (code *)(*(void **)(*local_80 + 0x20));
LAB_0080039c:
            lift_fcall((unsigned long)((unsigned long)pcVar9));
          }
          else if (local_80 != (long *)0x0) {
            pcVar9 = (code *)(*(void **)(*local_80 + 0x28));
            goto LAB_0080039c;
          }
          if (((byte)((unsigned char *)frame_118)[0] & 1) != 0) {
            lift_delete((*((void **)((char *)frame_118 + 0x10))));
          }
        }
        else {
          plVar6 = (long *)param_3[4];
          local_100 = uVar8;
          if (plVar6 == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
                    /* try { // try from 0080040c to 0080040f has its CatchHandler @ 0080041c */
            FUN_0040ea94();
          }
                    /* try { // try from 00800338 to 0080033f has its CatchHandler @ 008004a0 */
          uVar8 = lift_icall((void *)(*plVar6 + 0x30), plVar6,&local_100);
        }
        if ((uVar8 & 1) != 0) {
          uVar12 = 1;
          goto joined_r0x00800404;
        }
      }
      puVar15 = (ulong *)(puVar15 + 1);
    } while (puVar15 != puVar1);
  }
  uVar12 = 0;
joined_r0x00800404:
  if (((*((ulong *)((char *)frame_c0 + 0x0))) & 1) != 0) {
    lift_delete((*((undefined1 **)((char *)frame_c0 + 0x10))));
  }
  if (*(long *)(lVar4 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar12;
}


static lift_fn_register lift_reg_cocos2d_Node_doEnumerate(0x70009cUL, (void *)static_cast<undefined8 (*)(Node *, void *, long *)>(&cocos2d_Node_doEnumerate));
