#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00848e64(long *param_1,long *param_2) LIFT_C_LABEL("FUN_00848e64");
// sortEventListeners @ 0x8439e4

/* cocos2d_EventDispatcher_sortEventListeners(lift_string const&) */

void __thiscall
cocos2d_EventDispatcher_sortEventListeners(EventDispatcher *self,void *param_1)

{
  uint uVar1;
  long lVar2;
  long lVar3;
  long *plVar4;
  ulong uVar5;
  uint uVar6;
  undefined8 *puVar7;
  long *plVar8;
  
  lVar2 = std::
          __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x38),param_1);
  if ((lVar2 != 0) && (uVar1 = *(uint *)(lVar2 + 0x28), uVar1 != 0)) {
    *(undefined4 *)(lVar2 + 0x28) = 0;
    if (((uVar1 & 1) != 0) &&
       (((lVar3 = std::
                  __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
                  ::
                  find<lift_string>
                            ((void
                              *)(((unsigned char *)self) + 0x10),param_1), lVar3 != 0 &&
         (puVar7 = *(undefined8 **)(lVar3 + 0x28), puVar7 != (undefined8 *)0x0)) &&
        (plVar8 = (long *)*puVar7, plVar8 != (long *)0x0)))) {
      FUN_00848e64((long *)(*plVar8), (long *)(plVar8[1]));
      if ((long *)*plVar8 == (long *)plVar8[1]) {
        uVar5 = 0;
      }
      else {
        uVar6 = 0;
        plVar4 = (long *)*plVar8;
        do {
          lVar3 = *plVar4;
          uVar6 = uVar6 - (*(int *)(lVar3 + 100) >> 0x1f);
          if ((long *)plVar8[1] + -1 == plVar4) break;
          plVar4 = (long *)(plVar4 + 1);
        } while (*(int *)(lVar3 + 100) < 0);
        uVar5 = (ulong)uVar6;
      }
      puVar7[2] = (undefined8)(uVar5);
    }
    if ((uVar1 >> 1 & 1) != 0) {
      lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
      if (*(Node **)(lVar3 + 0x140) != (Node *)0x0) {
        cocos2d_EventDispatcher_sortEventListenersOfSceneGraphPriority(self,param_1,*(Node **)(lVar3 + 0x140));
        return;
      }
      *(undefined4 *)(lVar2 + 0x28) = 2;
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_sortEventListeners(0x7439e4UL, (void *)static_cast<void (*)(EventDispatcher *, void *)>(&cocos2d_EventDispatcher_sortEventListeners));
