#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// doEnumerateRecursive @ 0x7ffe1c

/* cocos2d_Node_doEnumerateRecursive(cocos2d::Node const*, lift_string const&, std::function<bool
   (cocos2d::Node*)>) const */

uint __thiscall
cocos2d_Node_doEnumerateRecursive(Node *self,Node *param_1,void *param_2,long *param_4)

{
  undefined8 *puVar1;
  long lVar2;
  uint uVar3;
  long *plVar4;
  ulong uVar5;
  code *pcVar6;
  undefined8 uVar7;
  uint uVar8;
  undefined8 *puVar9;
    alignas(8) unsigned char frame_e8[0x18];
  long alStack_d0 [4];
  long *local_b0;
  long alStack_a0 [4];
  long *local_80;
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  lift_string_basic_string(((lift_string *)frame_e8),param_2);
  plVar4 = (long *)param_4[4];
  if (plVar4 == (long *)0x0) {
    local_80 = (long *)0x0;
  }
  else if (param_4 == plVar4) {
    local_80 = (long *)(alStack_a0);
    lift_icall((void *)(*plVar4 + 0x18), plVar4,alStack_a0);
  }
  else {
                    /* try { // try from 007ffe7c to 007ffea7 has its CatchHandler @ 00800000 */
    local_80 = (long *)lift_icall((void *)(*plVar4 + 0x10), (void *)plVar4);
  }
                    /* try { // try from 007ffea8 to 007ffebb has its CatchHandler @ 00800010 */
  uVar5 = (decltype(uVar5))cocos2d_Node_doEnumerate(param_1,((lift_string *)frame_e8),alStack_a0);
  if (alStack_a0 == local_80) {
    pcVar6 = (code *)(*(void **)(*local_80 + 0x20));
  }
  else {
    if (local_80 == (long *)0x0) goto LAB_007ffee8;
    pcVar6 = (code *)(*(void **)(*local_80 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar6));
LAB_007ffee8:
  if (((byte)((unsigned char *)frame_e8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_e8 + 0x10))));
  }
  if ((uVar5 & 1) == 0) {
    plVar4 = (long *)lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x238), param_1);
    puVar9 = (undefined8 *)*plVar4;
    puVar1 = (undefined8 *)plVar4[1];
    if (puVar9 == puVar1) {
      uVar8 = 0;
    }
    else {
      uVar8 = 0;
      do {
        plVar4 = (long *)param_4[4];
        uVar7 = *puVar9;
        if (plVar4 == (long *)0x0) {
          local_b0 = (long *)0x0;
        }
        else if (param_4 == plVar4) {
          local_b0 = (long *)(alStack_d0);
          lift_icall((void *)(*plVar4 + 0x18), plVar4,alStack_d0);
        }
        else {
          local_b0 = (long *)lift_icall((void *)(*plVar4 + 0x10), (void *)plVar4);
        }
                    /* try { // try from 007fff64 to 007fff77 has its CatchHandler @ 00800058 */
        uVar3 = (decltype(uVar3))cocos2d_Node_doEnumerateRecursive(self,uVar7,param_2,alStack_d0);
        if (alStack_d0 == local_b0) {
          pcVar6 = (code *)(*(void **)(*local_b0 + 0x20));
LAB_007fffa0:
          lift_fcall((unsigned long)((unsigned long)pcVar6));
        }
        else if (local_b0 != (long *)0x0) {
          pcVar6 = (code *)(*(void **)(*local_b0 + 0x28));
          goto LAB_007fffa0;
        }
        if ((uVar3 & 1) != 0) goto LAB_007fffbc;
        puVar9 = (undefined8 *)(puVar9 + 1);
        uVar8 = uVar8 | uVar3;
      } while (puVar1 != puVar9);
    }
  }
  else {
LAB_007fffbc:
    uVar8 = 1;
  }
  if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar8 & 1;
}


static lift_fn_register lift_reg_cocos2d_Node_doEnumerateRecursive(0x6ffe1cUL, (void *)static_cast<uint (*)(Node *, Node *, void *, long *)>(&cocos2d_Node_doEnumerateRecursive));
