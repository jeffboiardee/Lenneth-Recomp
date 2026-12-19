#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00847858(long *param_1,long *param_2,long *param_3) LIFT_C_LABEL("FUN_00847858");
// sortEventListenersOfSceneGraphPriority @ 0x844320

/* cocos2d_EventDispatcher_sortEventListenersOfSceneGraphPriority(lift_string const&, cocos2d::Node*) */

void __thiscall
cocos2d_EventDispatcher_sortEventListenersOfSceneGraphPriority(EventDispatcher *self,void *param_1,Node *param_2)

{
  long lVar1;
  undefined8 *puVar2;
  long lVar3;
  long lVar4;
  undefined8 *puVar5;
  void *pvVar6;
  EventDispatcher *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  lVar3 = std::
          __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x10),param_1);
  if (((lVar3 != 0) && (*(long *)(lVar3 + 0x28) != 0)) &&
     (puVar5 = *(undefined8 **)(*(long *)(lVar3 + 0x28) + 8), puVar5 != (undefined8 *)0x0)) {
    *(undefined4 *)(((unsigned char *)self) + 0x128) = 0;
    if (*(long *)(((unsigned char *)self) + 0xa0) != 0) {
      puVar2 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x98));
      while (puVar2 != (void *)0x0) {
        pvVar6 = (void *)*puVar2;
        lift_delete(puVar2);
        puVar2 = (undefined8 *)(pvVar6);
      }
      lVar3 = *(long *)(((unsigned char *)self) + 0x90);
      *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
      if (lVar3 != 0) {
        lVar4 = 0;
        do {
          *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x88) + lVar4 * 8) = 0;
          lVar4 = lVar4 + 1;
        } while (lVar3 != lVar4);
      }
      *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
    }
    cocos2d_EventDispatcher_visitTarget(self,param_2,true);
    local_50 = (EventDispatcher *)(self);
    FUN_00847858((long *)(*puVar5), (long *)(puVar5[1]), (long *)(&local_50));
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_sortEventListenersOfSceneGraphPriority(0x744320UL, (void *)static_cast<void (*)(EventDispatcher *, void *, Node *)>(&cocos2d_EventDispatcher_sortEventListenersOfSceneGraphPriority));
