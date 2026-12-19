#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addEventListenerWithFixedPriority @ 0x842834

/* cocos2d_EventDispatcher_addEventListenerWithFixedPriority(cocos2d::EventListener*, int) */

void __thiscall
cocos2d_EventDispatcher_addEventListenerWithFixedPriority__0x842834(EventDispatcher *self,EventListener *param_1,int param_2)

{
  undefined8 *puVar1;
  long lVar2;
  ulong uVar3;
  EventListener *local_40;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  uVar3 = lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x10), param_1);
  if ((uVar3 & 1) != 0) {
    *(undefined8 *)(((unsigned char *)param_1) + 0x68) = 0;
    *(int *)(((unsigned char *)param_1) + 100) = param_2;
    ((unsigned char *)param_1)[0x70] = (unsigned char)0x0;
    ((unsigned char *)param_1)[0x60] = (unsigned char)0x1;
    local_40 = (EventListener *)(param_1);
    if (*(int *)(((unsigned char *)self) + 0x120) == 0) {
      cocos2d_EventDispatcher_forceAddEventListener(self,param_1);
    }
    else {
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xe0));
      if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0xe8)) {
        lift_vector_push_back<EventListener*>((void
                    *)(((unsigned char *)self) + 0xd8),&local_40);
      }
      else {
        *puVar1 = (undefined8)(param_1);
        *(undefined8 **)(((unsigned char *)self) + 0xe0) = puVar1 + 1;
      }
    }
    cocos2d_Ref_retain((Ref *)local_40);
  }
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_addEventListenerWithFixedPriority(0x742834UL, (void *)static_cast<void (*)(EventDispatcher *, EventListener *, int)>(&cocos2d_EventDispatcher_addEventListenerWithFixedPriority__0x842834));
