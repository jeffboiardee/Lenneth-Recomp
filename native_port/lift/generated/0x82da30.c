#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// handleTouchesBegin @ 0x82da30

/* cocos2d_GLView_handleTouchesBegin(int, long*, float*, float*) */

void __thiscall
cocos2d_GLView_handleTouchesBegin(GLView *self,int param_1,long *param_2,float *param_3,float *param_4)

{
  undefined *puVar1;
  long lVar2;
  Ref *this_00;
  void *p_Var3;
  void *p_Var4;
  long lVar5;
  long lVar6;
  void *p_Var7;
  ulong uVar8;
  float fVar9;
  float fVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  Ref *local_b0;
  undefined *local_a8 [4];
  undefined4 local_88;
  undefined8 *local_80;
  undefined8 *local_78;
  undefined8 *puStack_70;
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  cocos2d_EventTouch_EventTouch((EventTouch *)local_a8);
  if (0 < param_1) {
    uVar8 = 0;
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4720) + 0x10;
    do {
      fVar9 = param_3[uVar8];
      lVar6 = param_2[uVar8];
      fVar10 = param_4[uVar8];
      if ((void *)lift_load(&DAT_00d872d8, 0, 8) == (void *)0x0) {
LAB_0082db20:
        if (((*(int32_t *)&DAT_00d87360) & 1) == 0) {
          lVar5 = 0;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 1 & 1) == 0) {
          lVar5 = 1;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 2 & 1) == 0) {
          lVar5 = 2;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 3 & 1) == 0) {
          lVar5 = 3;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 4 & 1) == 0) {
          lVar5 = 4;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 5 & 1) == 0) {
          lVar5 = 5;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 6 & 1) == 0) {
          lVar5 = 6;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 7 & 1) == 0) {
          lVar5 = 7;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 8 & 1) == 0) {
          lVar5 = 8;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 9 & 1) == 0) {
          lVar5 = 9;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 10 & 1) == 0) {
          lVar5 = 10;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 0xb & 1) == 0) {
          lVar5 = 0xb;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 0xc & 1) == 0) {
          lVar5 = 0xc;
        }
        else if (((*(int32_t *)&DAT_00d87360) >> 0xd & 1) == 0) {
          lVar5 = 0xd;
        }
        else {
          if (((*(int32_t *)&DAT_00d87360) >> 0xe & 1) != 0) goto LAB_0082dac0;
          lVar5 = 0xe;
        }
        *(uint32_t *)&DAT_00d87360 = (uint32_t)(1 << lVar5 | (*(int32_t *)&DAT_00d87360));
        this_00 = (Ref *)(lift_new(0x38));
        if (this_00 != (Ref *)0x0) {
                    /* try { // try from 0082dc08 to 0082dc0f has its CatchHandler @ 0082ddec */
          cocos2d_Ref_Ref(this_00);
          *(undefined4 *)(((unsigned char *)this_00) + 0xc) = 0;
          ((unsigned char *)this_00)[0x10] = (unsigned char)0x0;
          *(undefined **)this_00 = puVar1;
          *(undefined8 *)(((unsigned char *)this_00) + 0x1c) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x14) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x2c) = 0;
          *(undefined8 *)(((unsigned char *)this_00) + 0x24) = 0;
        }
        (&DAT_00d872e8)[lVar5] = this_00;
        uVar11 = *(undefined8 *)(((unsigned char *)self) + 0x1c);
        uVar12 = *(undefined8 *)(((unsigned char *)self) + 0x48);
        *(int *)(((unsigned char *)this_00) + 0xc) = (int)lVar5;
        *(undefined8 *)(((unsigned char *)this_00) + 0x24) = *(undefined8 *)(((unsigned char *)this_00) + 0x1c);
        *(ulong *)(((unsigned char *)this_00) + 0x1c) =
             CONCAT44((fVar10 - lift_f32hi((uint64_t)(uVar11))) / lift_f32hi((uint64_t)(uVar12)),
                      (fVar9 - lift_f32lo((uint64_t)(uVar11))) / lift_f32lo((uint64_t)(uVar12)));
        *(undefined4 *)(((unsigned char *)this_00) + 0x2c) = 0;
        *(undefined4 *)(((unsigned char *)this_00) + 0x30) = 0;
        local_b0 = (Ref *)(this_00);
        if (((unsigned char *)this_00)[0x10] == (unsigned char)0x0) {
          ((unsigned char *)this_00)[0x10] = (unsigned char)0x1;
          *(undefined8 *)(((unsigned char *)this_00) + 0x14) = *(undefined8 *)(((unsigned char *)this_00) + 0x1c);
          *(undefined8 *)(((unsigned char *)this_00) + 0x24) = *(undefined8 *)(((unsigned char *)this_00) + 0x1c);
          if ((void *)lift_load(&DAT_00d872d8, 0, 8) == (void *)0x0) goto LAB_0082dcd4;
LAB_0082dc78:
          p_Var4 = (void *)&DAT_00d872d8;
          p_Var7 = (decltype(p_Var7))lift_load(&DAT_00d872d8, 0, 8);
          while( true ) {
            while (p_Var3 = p_Var7, lVar6 < *(long *)((char *)p_Var7 + 0x20)) {
              if (*(void **)p_Var7 == (void *)0x0) {
                if (*(long *)p_Var7 != 0) goto LAB_0082dd40;
                goto LAB_0082dce4;
              }
              p_Var4 = (void *)(p_Var7);
              p_Var7 = (void *)(*(void **)p_Var7);
            }
            if (lVar6 <= *(long *)((char *)p_Var7 + 0x20)) break;
            p_Var4 = (void *)((char *)p_Var7 + 8);
            if (*(void **)p_Var4 == (void *)0x0) break;
            p_Var7 = (void *)(*(void **)p_Var4);
          }
        }
        else {
          if ((void *)lift_load(&DAT_00d872d8, 0, 8) != (void *)0x0) goto LAB_0082dc78;
LAB_0082dcd4:
          p_Var3 = (void *)&DAT_00d872d8;
          p_Var4 = (void *)&DAT_00d872d8;
        }
        p_Var7 = (void *)(p_Var4);
        if (*(long *)p_Var7 == 0) {
LAB_0082dce4:
                    /* try { // try from 0082dce4 to 0082dcef has its CatchHandler @ 0082dde4 */
          p_Var4 = (void *)(lift_new(0x30));
          *(long *)((char *)p_Var4 + 0x20) = lVar6;
          *(int *)((char *)p_Var4 + 0x28) = (int)lVar5;
          *(undefined8 *)p_Var4 = 0;
          *(undefined8 *)((char *)p_Var4 + 8) = 0;
          *(void **)((char *)p_Var4 + 0x10) = p_Var3;
          *(void **)p_Var7 = p_Var4;
          if ((long *)*(long *)lift_load(&DAT_00d872d0, 0, 8) != (long *)0x0) {
            p_Var4 = (void *)(*(void **)p_Var7);
            *(uint64_t *)&DAT_00d872d0 = (uint64_t)((long *)*(*(int64_t *)&DAT_00d872d0));
          }
          std::__tree_balance_after_insert<std::__tree_node_base<void*>*>
                    ((*(int64_t *)&DAT_00d872d8),p_Var4);
          *(uint64_t *)&DAT_00d872e0 = (uint64_t)(lift_load(&DAT_00d872e0, 0, 8) + 1);
        }
LAB_0082dd40:
        if (local_78 == puStack_70) {
                    /* try { // try from 0082dd4c to 0082dd57 has its CatchHandler @ 0082dde0 */
          lift_vector_push_back<cocos2d::Touch*>((void *)&local_80,
                     (Touch **)&local_b0);
        }
        else {
          *local_78 = (undefined8)(local_b0);
          local_78 = (undefined8 *)(local_78 + 1);
        }
      }
      else {
        p_Var4 = (void *)&DAT_00d872d8;
        p_Var3 = (decltype(p_Var3))lift_load(&DAT_00d872d8, 0, 8);
        do {
          if (lVar6 <= *(long *)((char *)p_Var3 + 0x20)) {
            p_Var4 = (void *)(p_Var3);
          }
          p_Var3 = (void *)(*(void **)((char *)p_Var3 + (ulong)(*(long *)((char *)p_Var3 + 0x20) < lVar6) * 8));
        } while (p_Var3 != (void *)0x0);
        if ((p_Var4 == (void *)&DAT_00d872d8) || (lVar6 < *(long *)((char *)p_Var4 + 0x20)))
        goto LAB_0082db20;
      }
LAB_0082dac0:
      uVar8 = uVar8 + 1;
    } while (uVar8 != (uint)param_1);
  }
  if (local_78 != local_80) {
    local_88 = 0;
                    /* try { // try from 0082dd6c to 0082dd7b has its CatchHandler @ 0082dddc */
    lVar6 = (decltype(lVar6))cocos2d_Director_getInstance();
    cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(lVar6 + 0xb0),(Event *)local_a8);
  }
  local_a8[0] = (*(unsigned char **)&PTR_vtable_00bc50d0) + 0x10;
  if (local_80 != (undefined8 *)0x0) {
    local_78 = (undefined8 *)(local_80);
    lift_delete(local_80);
  }
  cocos2d_Event_dtor((Event *)local_a8);
  if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLView_handleTouchesBegin(0x72da30UL, (void *)static_cast<void (*)(GLView *, int, long *, float *, float *)>(&cocos2d_GLView_handleTouchesBegin));
