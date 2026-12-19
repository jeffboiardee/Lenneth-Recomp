#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// handleTouchesMove @ 0x82de84

/* cocos2d_GLView_handleTouchesMove(int, long*, float*, float*, float*, float*) */

void __thiscall
cocos2d_GLView_handleTouchesMove(GLView *self,int param_1,long *param_2,float *param_3,float *param_4,float *param_5,
          float *param_6)

{
  long lVar1;
  long lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  ulong uVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  Touch *local_b0;
  undefined *local_a8 [4];
  undefined4 local_88;
  long *local_80;
  long *local_78;
  long *plStack_70;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  cocos2d_EventTouch_EventTouch((EventTouch *)local_a8);
  if (0 < param_1) {
    uVar5 = 0;
    do {
      lVar2 = param_2[uVar5];
      fVar6 = param_3[uVar5];
      fVar9 = param_4[uVar5];
      fVar7 = 0.0;
      fVar8 = 0.0;
      if (param_5 != (float *)0x0) {
        fVar8 = param_5[uVar5];
      }
      if (param_6 != (float *)0x0) {
        fVar7 = param_6[uVar5];
      }
      if ((undefined8 *)lift_load(&DAT_00d872d8, 0, 8) != (undefined8 *)0x0) {
        puVar3 = (undefined8 *)(&DAT_00d872d8);
        puVar4 = (decltype(puVar4))lift_load(&DAT_00d872d8, 0, 8);
        do {
          if (lVar2 <= (long)puVar4[4]) {
            puVar3 = (undefined8 *)(puVar4);
          }
          puVar4 = (undefined8 *)puVar4[(long)puVar4[4] < lVar2];
        } while (puVar4 != (undefined8 *)0x0);
        if (((undefined8 **)puVar3 != &DAT_00d872d8) && ((long)puVar3[4] <= lVar2)) {
          local_b0 = (Touch *)(&DAT_00d872e8)[*(int *)(puVar3 + 5)];
          if (local_b0 == (Touch *)0x0) goto LAB_0082e014;
          uVar11 = *(undefined8 *)(((unsigned char *)self) + 0x1c);
          uVar10 = *(undefined8 *)(((unsigned char *)self) + 0x48);
          *(int *)(((unsigned char *)local_b0) + 0xc) = *(int *)(puVar3 + 5);
          *(undefined8 *)(((unsigned char *)local_b0) + 0x24) = *(undefined8 *)(((unsigned char *)local_b0) + 0x1c);
          *(ulong *)(((unsigned char *)local_b0) + 0x1c) =
               CONCAT44((fVar9 - lift_f32hi((uint64_t)(uVar11))) / lift_f32hi((uint64_t)(uVar10)),
                        (fVar6 - lift_f32lo((uint64_t)(uVar11))) / lift_f32lo((uint64_t)(uVar10)));
          *(float *)(((unsigned char *)local_b0) + 0x2c) = fVar8;
          *(float *)(((unsigned char *)local_b0) + 0x30) = fVar7;
          if (((unsigned char *)local_b0)[0x10] == (unsigned char)0x0) {
            ((unsigned char *)local_b0)[0x10] = (unsigned char)0x1;
            *(undefined8 *)(((unsigned char *)local_b0) + 0x14) = *(undefined8 *)(((unsigned char *)local_b0) + 0x1c);
            *(undefined8 *)(((unsigned char *)local_b0) + 0x24) = *(undefined8 *)(((unsigned char *)local_b0) + 0x1c);
          }
          if (local_78 == plStack_70) {
                    /* try { // try from 0082dfe0 to 0082dfeb has its CatchHandler @ 0082e078 */
            lift_vector_push_back<cocos2d::Touch*>((void *)&local_80,
                       &local_b0);
          }
          else {
            *local_78 = (long)local_b0;
            local_78 = (long *)(local_78 + 1);
          }
        }
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 != (uint)param_1);
  }
  if (local_78 != local_80) {
    local_88 = 1;
                    /* try { // try from 0082e004 to 0082e013 has its CatchHandler @ 0082e074 */
    lVar2 = (decltype(lVar2))cocos2d_Director_getInstance();
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(lVar2 + 0xb0),(Event *)local_a8);
  }
LAB_0082e014:
  local_a8[0] = (*(unsigned char **)&PTR_vtable_00bc50d0) + 0x10;
  if (local_80 != (long *)0x0) {
    local_78 = (long *)(local_80);
    lift_delete(local_80);
  }
  cocos2d_Event_dtor((Event *)local_a8);
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


