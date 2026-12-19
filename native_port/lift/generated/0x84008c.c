#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// push_back @ 0x84008c

/* cocos2d_EventDispatcher_EventListenerVector_push_back(cocos2d::EventListener*) */

void __thiscall
cocos2d_EventDispatcher_EventListenerVector_push_back(EventListenerVector *self,EventListener *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  void *pvVar3;
  long *plVar4;
  void *pvVar5;
  void *this_00;
  long lVar6;
  EventListener *local_70;
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  local_70 = (EventListener *)(param_1);
  if (*(int *)(((unsigned char *)param_1) + 100) == 0) {
    if (*(long *)(((unsigned char *)self) + 8) == 0) {
      plVar4 = (long *)(lift_new(0x18));
      if (plVar4 != (long *)0x0) {
        *plVar4 = 0;
        plVar4[1] = 0;
        plVar4[2] = 0;
      }
      *(long **)(((unsigned char *)self) + 8) = plVar4;
      pvVar3 = (void *)*plVar4;
      if ((ulong)(plVar4[2] - (long)pvVar3 >> 3) < 100) {
        lVar6 = plVar4[1] - (long)pvVar3;
        pvVar5 = (decltype(pvVar5))lift_new(800);
        if (0 < lVar6) {
          __memcpy_chk(pvVar5,pvVar3,lVar6,800);
          pvVar3 = (void *)*plVar4;
        }
        *plVar4 = (long)pvVar5;
        plVar4[1] = (long)pvVar5 + lVar6;
        plVar4[2] = (long)pvVar5 + 800;
        if (pvVar3 != (void *)0x0) {
          lift_delete(pvVar3);
        }
      }
    }
    this_00 = *(void **)
               (((unsigned char *)self) + 8);
    puVar1 = (undefined8 *)(*(undefined8 **)((char *)this_00 + 8));
    if (puVar1 != *(undefined8 **)((char *)this_00 + 0x10)) {
      *puVar1 = (undefined8)(param_1);
      *(undefined8 **)((char *)this_00 + 8) = puVar1 + 1;
      goto LAB_008401e0;
    }
  }
  else {
    this_00 = *(void **)
               self;
    if (this_00 ==
        (void *)0x0) {
      this_00 = (decltype(this_00))lift_new(0x18);
      *(undefined8 *)((char *)this_00 + 8) = 0;
      *(undefined8 *)((char *)this_00 + 0x10) = 0;
      *(undefined8 *)this_00 = 0;
      *(void **)self =
           this_00;
      pvVar3 = (decltype(pvVar3))lift_new(800);
      *(void **)((char *)this_00 + 8) = pvVar3;
      *(void **)this_00 = pvVar3;
      *(long *)((char *)this_00 + 0x10) = (long)pvVar3 + 800;
    }
    puVar1 = (undefined8 *)(*(undefined8 **)((char *)this_00 + 8));
    if (puVar1 != *(undefined8 **)((char *)this_00 + 0x10)) {
      *puVar1 = (undefined8)(param_1);
      *(undefined8 **)((char *)this_00 + 8) = puVar1 + 1;
      goto LAB_008401e0;
    }
  }
  lift_vector_push_back<EventListener*>(this_00,&local_70);
LAB_008401e0:
  if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_EventListenerVector_push_back(0x74008cUL, (void *)static_cast<void (*)(EventListenerVector *, EventListener *)>(&cocos2d_EventDispatcher_EventListenerVector_push_back));
