#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
extern "C" void FUN_0040ea94(void);
// dispatchTouchEventToListeners @ 0x842d5c

/* cocos2d_EventDispatcher_dispatchTouchEventToListeners(cocos2d::EventDispatcher::EventListenerVector*,
   std::function<bool (cocos2d::EventListener*)> const&) */

void __thiscall
cocos2d_EventDispatcher_dispatchTouchEventToListeners(EventDispatcher *self,EventListenerVector *param_1,function *param_2)

{
  long *plVar1;
  EventListener **ppEVar2;
  EventListener **ppEVar3;
  ushort uVar4;
  long lVar5;
  undefined *puVar6;
  long *plVar7;
  ulong uVar8;
  long lVar9;
  void *pvVar10;
  long *plVar11;
  ulong uVar12;
  long lVar13;
  EventListener *pEVar14;
  long *plVar15;
  Scene *this_00;
  bool bVar16;
  undefined8 *puVar17;
  ulong uVar18;
  undefined8 *local_a0;
  undefined8 *local_98;
  long *local_88;
  long *local_80;
  long *plStack_78;
  long local_70;
  long local_68;
  
  lVar5 = tpidr_el0;
  local_68 = *(long *)(lVar5 + 0x28);
  plVar1 = (long *)(*(long **)param_1);
  puVar17 = (undefined8 *)(*(undefined8 **)(((unsigned char *)param_1) + 8));
  if (plVar1 != (long *)0x0) {
    lVar9 = *plVar1;
    if ((lVar9 != plVar1[1]) && (lVar13 = *(long *)(((unsigned char *)param_1) + 0x10), 0 < lVar13)) {
      if (plVar1[1] != lVar9) {
        uVar18 = 0;
        do {
          plVar15 = (long *)(*(long **)(lVar9 + uVar18 * 8));
          if (((*(char *)((long)plVar15 + 0x71) != '\0') && ((char)plVar15[0xe] == '\0')) &&
             ((char)plVar15[0xc] != '\0')) {
            plVar7 = (long *)(*(long **)(((unsigned char *)param_2) + 0x20));
            local_88 = (long *)(plVar15);
            if (plVar7 == (long *)0x0) goto LAB_0084304c;
            uVar8 = lift_icall((void *)(*plVar7 + 0x30), plVar7,&local_88);
            if ((uVar8 & 1) != 0) {
              bVar16 = true;
              cocos2d_Director_getInstance();
              goto LAB_00842f80;
            }
            lVar13 = *(long *)(((unsigned char *)param_1) + 0x10);
          }
          uVar18 = uVar18 + 1;
          if (lVar13 <= (long)uVar18) goto LAB_00842e20;
          lVar9 = *plVar1;
        } while (uVar18 < (ulong)(plVar1[1] - lVar9 >> 3));
      }
      goto LAB_00843000;
    }
  }
  uVar18 = 0;
LAB_00842e20:
  lVar9 = (decltype(lVar9))cocos2d_Director_getInstance();
  bVar16 = false;
  if ((puVar17 != (undefined8 *)0x0) &&
     (this_00 = *(Scene **)(lVar9 + 0x140), this_00 != (Scene *)0x0)) {
    local_80 = (long *)0x0;
    plStack_78 = (long *)0x0;
    local_88 = (long *)0x0;
    ppEVar3 = (EventListener **)puVar17[1];
    for (ppEVar2 = (EventListener **)*puVar17; ppEVar2 != ppEVar3; ppEVar2 = ppEVar2 + 1) {
      pEVar14 = (EventListener *)(*ppEVar2);
      if (((((unsigned char *)pEVar14)[0x71] != (unsigned char)0x0) && (((unsigned char *)pEVar14)[0x70] == (unsigned char)0x0)) &&
         (((unsigned char *)pEVar14)[0x60] != (unsigned char)0x0)) {
        if (local_80 == plStack_78) {
                    /* try { // try from 00842e8c to 00842e97 has its CatchHandler @ 00843058 */
          lift_vector_push_back<cocos2d::EventListener*>((void
                      *)&local_88,ppEVar2);
        }
        else {
          *local_80 = (long)pEVar14;
          local_80 = (long *)(local_80 + 1);
        }
      }
    }
                    /* try { // try from 00842e9c to 00842eaf has its CatchHandler @ 0084305c */
    pvVar10 = (void *)cocos2d_Scene_getCameras(this_00);
    std::vector<cocos2d::Camera*,std::allocator<cocos2d::Camera*>>::vector
              ((void *)&local_a0,
               pvVar10);
    puVar6 = (decltype(puVar6))lift_load(&PTR__visitingCamera_00bc4f58, 0, 8);
    if (local_98 != local_a0) {
      do {
        puVar17 = (undefined8 *)(local_98 + -1);
        plVar7 = (long *)*puVar17;
                    /* try { // try from 00842ee0 to 00842ee7 has its CatchHandler @ 0084306c */
        uVar8 = lift_icall((void *)(*plVar7 + 0x168), plVar7);
        plVar15 = (long *)(local_80);
        if (((uVar8 & 1) != 0) && (*(long **)puVar6 = plVar7, local_88 != local_80)) {
          uVar4 = *(ushort *)((long)plVar7 + 0x3f2);
          plVar7 = (long *)(local_88);
          do {
            lVar9 = *plVar7;
            if ((*(long *)(lVar9 + 0x68) != 0) &&
               ((*(ushort *)(*(long *)(lVar9 + 0x68) + 0x1fa) & uVar4) != 0)) {
              plVar11 = (long *)(*(long **)(((unsigned char *)param_2) + 0x20));
              local_70 = lVar9;
              if (plVar11 == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
                    /* try { // try from 00843048 to 0084304b has its CatchHandler @ 00843054 */
                FUN_0040ea94();
              }
                    /* try { // try from 00842f3c to 00842f43 has its CatchHandler @ 00843070 */
              uVar8 = lift_icall((void *)(*plVar11 + 0x30), plVar11,&local_70);
              if ((uVar8 & 1) != 0) {
                bVar16 = true;
                goto LAB_00842f58;
              }
            }
            plVar7 = (long *)(plVar7 + 1);
          } while (plVar15 != plVar7);
        }
        local_98 = (undefined8 *)(puVar17);
      } while (puVar17 != local_a0);
    }
    bVar16 = false;
LAB_00842f58:
    *(undefined8 *)lift_load(&PTR__visitingCamera_00bc4f58, 0, 8) = 0;
    if (local_a0 != (undefined8 *)0x0) {
      lift_delete(local_a0);
    }
    if (local_88 != (long *)0x0) {
      local_80 = (long *)(local_88);
      lift_delete(local_88);
    }
  }
LAB_00842f80:
  if ((!bVar16) && (plVar1 != (long *)0x0)) {
    lVar9 = *plVar1;
    uVar8 = plVar1[1] - lVar9 >> 3;
    if ((long)uVar18 < (long)uVar8) {
      if (uVar18 < uVar8) {
        do {
          plVar15 = (long *)(*(long **)(lVar9 + uVar18 * 8));
          if (((*(char *)((long)plVar15 + 0x71) != '\0') && ((char)plVar15[0xe] == '\0')) &&
             ((char)plVar15[0xc] != '\0')) {
            plVar7 = (long *)(*(long **)(((unsigned char *)param_2) + 0x20));
            local_88 = (long *)(plVar15);
            if (plVar7 == (long *)0x0) {
LAB_0084304c:
                    /* WARNING: Subroutine does not return */
              FUN_0040ea94();
            }
            uVar12 = lift_icall((void *)(*plVar7 + 0x30), plVar7,&local_88);
            if ((uVar12 & 1) != 0) goto LAB_00843008;
          }
          if (uVar8 - 1 == uVar18) goto LAB_00843008;
          lVar9 = *plVar1;
          uVar18 = uVar18 + 1;
        } while (uVar18 < (ulong)(plVar1[1] - lVar9 >> 3));
      }
LAB_00843000:
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("vector");
    }
  }
LAB_00843008:
  if (*(long *)(lVar5 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_dispatchTouchEventToListeners(0x742d5cUL, (void *)static_cast<void (*)(EventDispatcher *, EventListenerVector *, function *)>(&cocos2d_EventDispatcher_dispatchTouchEventToListeners));
