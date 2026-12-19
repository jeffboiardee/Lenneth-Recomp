#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00843848(lift_string
                  *param_1,long param_2) LIFT_C_LABEL("FUN_00843848");
extern "C" void FUN_00843e00(long *param_1,void *param_2) LIFT_C_LABEL("FUN_00843e00");
// updateListeners @ 0x843acc

/* cocos2d_EventDispatcher_updateListeners(cocos2d::Event*) */

void __thiscall cocos2d_EventDispatcher_updateListeners(EventDispatcher *self,Event *param_1)

{
  long lVar1;
  long lVar2;
  void *pvVar3;
  long *plVar4;
  undefined8 *puVar5;
  long *plVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  EventDispatcher *local_78;
  void *local_70 [2];
  char local_60;
  undefined7 uStack_5f;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if (*(int *)(((unsigned char *)self) + 0x120) < 2) {
    local_78 = (EventDispatcher *)(self);
    if (*(int *)(((unsigned char *)param_1) + 0xc) == 0) {
      FUN_00843e00((long *)(&local_78), (void *)(lift_load(&PTR_LISTENER_ID_00bc2b70, 0, 8)));
      FUN_00843e00((long *)(&local_78), (void *)(lift_load(&PTR_LISTENER_ID_00bc2540, 0, 8)));
      plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x20));
    }
    else {
      FUN_00843848((lift_string
                  *)(local_70), (long)(param_1));
                    /* try { // try from 00843b1c to 00843b27 has its CatchHandler @ 00843d00 */
      FUN_00843e00((long *)(&local_78), (void *)(local_70));
      if (((ulong)local_70[0] & 1) != 0) {
        lift_delete((void *)lift_load(&local_60, 0, 8));
      }
      plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x20));
    }
    if (plVar6 != (long *)0x0) {
      do {
        while( true ) {
          plVar4 = (long *)((undefined8 *)plVar6[5])[1];
          if (((plVar4 != (long *)0x0) && (*plVar4 != plVar4[1])) ||
             ((plVar4 = *(long **)plVar6[5], plVar4 != (long *)0x0 && (*plVar4 != plVar4[1]))))
          break;
          lVar2 = std::
                  __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
                  ::
                  find<lift_string>
                            ((void
                              *)(((unsigned char *)self) + 0x38),(void *)(plVar6 + 2));
          if (lVar2 != 0) {
            std::
            __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
            ::remove(local_70,(void
                               *)(((unsigned char *)self) + 0x38),lVar2);
            pvVar3 = local_70[0];
            local_70[0] = (void *)0x0;
            if (pvVar3 != (void *)0x0) {
              if ((local_60 != '\0') && ((*(byte *)((long)pvVar3 + 0x10) & 1) != 0)) {
                lift_delete(*(void **)((long)pvVar3 + 0x20));
              }
              lift_delete(pvVar3);
            }
          }
          puVar7 = (undefined8 *)plVar6[5];
          if (puVar7 != (undefined8 *)0x0) {
            puVar8 = (undefined8 *)puVar7[1];
            if (puVar8 != (undefined8 *)0x0) {
              pvVar3 = (void *)*puVar8;
              if (pvVar3 != (void *)0x0) {
                puVar8[1] = (undefined8)(pvVar3);
                lift_delete(pvVar3);
              }
              lift_delete(puVar8);
            }
            puVar8 = (undefined8 *)*puVar7;
            puVar7[1] = (undefined8)(0);
            if (puVar8 != (undefined8 *)0x0) {
              pvVar3 = (void *)*puVar8;
              if (pvVar3 != (void *)0x0) {
                puVar8[1] = (undefined8)(pvVar3);
                lift_delete(pvVar3);
              }
              lift_delete(puVar8);
            }
            lift_delete(puVar7);
          }
          plVar4 = (long *)*plVar6;
          std::
          __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
          ::remove(local_70,((unsigned char *)self) + 0x10,plVar6);
          pvVar3 = local_70[0];
          local_70[0] = (void *)0x0;
          if (pvVar3 != (void *)0x0) {
            if ((local_60 != '\0') && ((*(byte *)((long)pvVar3 + 0x10) & 1) != 0)) {
              lift_delete(*(void **)((long)pvVar3 + 0x20));
            }
            lift_delete(pvVar3);
          }
          plVar6 = (long *)(plVar4);
          if (plVar4 == (long *)0x0) goto LAB_00843c94;
        }
        plVar6 = (long *)*plVar6;
      } while (plVar6 != (long *)0x0);
    }
LAB_00843c94:
    puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xe0));
    puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xd8));
    if (*(undefined8 **)(((unsigned char *)self) + 0xd8) != puVar7) {
      do {
        puVar5 = (undefined8 *)(puVar8 + 1);
        cocos2d_EventDispatcher_forceAddEventListener(self,(EventListener *)*puVar8);
        puVar8 = (undefined8 *)(puVar5);
      } while (puVar7 != puVar5);
      *(undefined8 *)(((unsigned char *)self) + 0xe0) = *(undefined8 *)(((unsigned char *)self) + 0xd8);
    }
    if (*(long *)(((unsigned char *)self) + 0xf0) != *(long *)(((unsigned char *)self) + 0xf8)) {
      cocos2d_EventDispatcher_cleanToRemovedListeners(self);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_updateListeners(0x743accUL, (void *)static_cast<void (*)(EventDispatcher *, Event *)>(&cocos2d_EventDispatcher_updateListeners));
