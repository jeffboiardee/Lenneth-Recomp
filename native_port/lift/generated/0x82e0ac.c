#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// handleTouchesOfEndOrCancel @ 0x82e0ac

/* cocos2d_GLView_handleTouchesOfEndOrCancel(cocos2d::EventTouch::EventCode, int, long*, float*,
   float*) */

void __thiscall
cocos2d_GLView_handleTouchesOfEndOrCancel(GLView *self,undefined4 param_2,uint param_3,long param_4,long param_5,long param_6)

{
  long lVar1;
  long *plVar2;
  long *plVar3;
  void *p_Var4;
  void *p_Var5;
  void *p_Var6;
  long lVar7;
  ulong uVar8;
  float fVar9;
  float fVar10;
  undefined8 uVar11;
  undefined8 uVar12;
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
  if (0 < (int)param_3) {
    uVar8 = 0;
    do {
      if ((void *)lift_load(&DAT_00d872d8, 0, 8) != (void *)0x0) {
        lVar7 = *(long *)(param_4 + uVar8 * 8);
        fVar9 = *(float *)(param_5 + uVar8 * 4);
        fVar10 = *(float *)(param_6 + uVar8 * 4);
        p_Var6 = (void *)&DAT_00d872d8;
        p_Var4 = (decltype(p_Var4))lift_load(&DAT_00d872d8, 0, 8);
        do {
          if (lVar7 <= *(long *)((char *)p_Var4 + 0x20)) {
            p_Var6 = (void *)(p_Var4);
          }
          p_Var4 = (void *)(*(void **)((char *)p_Var4 + (ulong)(*(long *)((char *)p_Var4 + 0x20) < lVar7) * 8));
        } while (p_Var4 != (void *)0x0);
        if ((p_Var6 != (void *)&DAT_00d872d8) && (*(long *)((char *)p_Var6 + 0x20) <= lVar7)) {
          local_b0 = (Touch *)(&DAT_00d872e8)[*(int *)((char *)p_Var6 + 0x28)];
          if (local_b0 == (Touch *)0x0) goto LAB_0082e340;
          uVar12 = *(undefined8 *)(((unsigned char *)self) + 0x1c);
          uVar11 = *(undefined8 *)(((unsigned char *)self) + 0x48);
          *(int *)(((unsigned char *)local_b0) + 0xc) = *(int *)((char *)p_Var6 + 0x28);
          *(undefined8 *)(((unsigned char *)local_b0) + 0x24) = *(undefined8 *)(((unsigned char *)local_b0) + 0x1c);
          *(ulong *)(((unsigned char *)local_b0) + 0x1c) =
               CONCAT44((fVar10 - lift_f32hi((uint64_t)(uVar12))) / lift_f32hi((uint64_t)(uVar11)),
                        (fVar9 - lift_f32lo((uint64_t)(uVar12))) / lift_f32lo((uint64_t)(uVar11)));
          *(undefined4 *)(((unsigned char *)local_b0) + 0x2c) = 0;
          *(undefined4 *)(((unsigned char *)local_b0) + 0x30) = 0;
          if (((unsigned char *)local_b0)[0x10] == (unsigned char)0x0) {
            ((unsigned char *)local_b0)[0x10] = (unsigned char)0x1;
            *(undefined8 *)(((unsigned char *)local_b0) + 0x14) = *(undefined8 *)(((unsigned char *)local_b0) + 0x1c);
            *(undefined8 *)(((unsigned char *)local_b0) + 0x24) = *(undefined8 *)(((unsigned char *)local_b0) + 0x1c);
          }
          if (local_78 == plStack_70) {
                    /* try { // try from 0082e21c to 0082e227 has its CatchHandler @ 0082e3a4 */
            lift_vector_push_back<cocos2d::Touch*>((void *)&local_80,
                       &local_b0);
          }
          else {
            *local_78 = (long)local_b0;
            local_78 = (long *)(local_78 + 1);
          }
          (&DAT_00d872e8)[*(int *)((char *)p_Var6 + 0x28)] = 0;
          if (*(uint *)((char *)p_Var6 + 0x28) < 0xf) {
            DAT_00d87360 = (*(int32_t *)&DAT_00d87360) &
                           (1 << (ulong)(*(uint *)((char *)p_Var6 + 0x28) & 0x1f) ^ 0xffffffffU);
          }
          if ((void *)lift_load(&DAT_00d872d8, 0, 8) != (void *)0x0) {
            p_Var6 = (void *)&DAT_00d872d8;
            p_Var4 = (decltype(p_Var4))lift_load(&DAT_00d872d8, 0, 8);
            do {
              if (lVar7 <= *(long *)((char *)p_Var4 + 0x20)) {
                p_Var6 = (void *)(p_Var4);
              }
              p_Var4 = *(void **)
                        ((char *)p_Var4 + (ulong)(*(long *)((char *)p_Var4 + 0x20) < lVar7) * 8);
            } while (p_Var4 != (void *)0x0);
            if ((p_Var6 != (void *)&DAT_00d872d8) && (*(long *)((char *)p_Var6 + 0x20) <= lVar7)
               ) {
              p_Var4 = (void *)(*(void **)((char *)p_Var6 + 8));
              if (*(void **)((char *)p_Var6 + 8) == (void *)0x0) {
                p_Var4 = (void *)((char *)p_Var6 + 0x10);
                p_Var5 = (void *)(*(void **)p_Var4);
                if (*(void **)p_Var5 != p_Var6) {
                  do {
                    lVar7 = *(long *)p_Var4;
                    p_Var4 = (void *)(lVar7 + 0x10);
                    p_Var5 = (void *)(*(void **)p_Var4);
                  } while (*(long *)p_Var5 != lVar7);
                }
              }
              else {
                do {
                  p_Var5 = (void *)(p_Var4);
                  p_Var4 = (void *)(*(void **)p_Var5);
                } while (*(void **)p_Var5 != (void *)0x0);
              }
              if ((*(int64_t *)&DAT_00d872d0) == p_Var6) {
                *(uint64_t *)&DAT_00d872d0 = (uint64_t)(p_Var5);
              }
              *(uint64_t *)&DAT_00d872e0 = (uint64_t)(lift_load(&DAT_00d872e0, 0, 8) + -1);
              lift_tree_remove((*(int64_t *)&DAT_00d872d8),p_Var6)
              ;
              lift_delete(p_Var6);
            }
          }
        }
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 != param_3);
  }
  if (local_78 != local_80) {
    local_88 = param_2;
                    /* try { // try from 0082e310 to 0082e31f has its CatchHandler @ 0082e3a0 */
    lVar7 = (decltype(lVar7))cocos2d_Director_getInstance();
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(lVar7 + 0xb0),(Event *)local_a8);
    plVar3 = (long *)(local_78);
    for (plVar2 = (long *)(local_80); plVar2 != plVar3; plVar2 = plVar2 + 1) {
                    /* try { // try from 0082e330 to 0082e333 has its CatchHandler @ 0082e3a8 */
      cocos2d_Ref_release((Ref *)*plVar2);
    }
  }
LAB_0082e340:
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


static lift_fn_register lift_reg_cocos2d_GLView_handleTouchesOfEndOrCancel(0x72e0acUL, (void *)static_cast<void (*)(GLView *, undefined4, uint, long, long, long)>(&cocos2d_GLView_handleTouchesOfEndOrCancel));
