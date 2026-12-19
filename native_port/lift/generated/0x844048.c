#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cleanToRemovedListeners @ 0x844048

/* cocos2d_EventDispatcher_cleanToRemovedListeners() */

void __thiscall cocos2d_EventDispatcher_cleanToRemovedListeners(EventDispatcher *self)

{
  long *plVar1;
  long *plVar2;
  long *plVar3;
  long *plVar4;
  size_t sVar5;
  bool bVar6;
  long lVar7;
  void *pvVar8;
  undefined8 *puVar9;
  long *plVar10;
  long *plVar11;
  long *plVar12;
  long *plVar13;
  
  plVar12 = (long *)(*(long **)(((unsigned char *)self) + 0xf0));
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0xf8));
  if (plVar12 != plVar3) {
    do {
      lVar7 = std::
              __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
              ::
              find<lift_string>
                        ((void
                          *)(((unsigned char *)self) + 0x10),(void *)(*plVar12 + 0x48));
      if (lVar7 == 0) {
LAB_0084426c:
        if ((Ref *)*plVar12 != (Ref *)0x0) {
          cocos2d_Ref_release((Ref *)*plVar12);
        }
      }
      else {
        plVar13 = (long *)(*(long **)(lVar7 + 0x28));
        plVar2 = (long *)*plVar13;
        plVar4 = (long *)plVar13[1];
        if (plVar4 == (long *)0x0) {
LAB_0084414c:
          bVar6 = false;
          if (plVar2 == (long *)0x0) goto LAB_008441e8;
LAB_00844154:
          plVar11 = (long *)*plVar2;
          plVar10 = (long *)plVar2[1];
          if ((plVar11 != plVar10) && (*plVar11 != *plVar12)) {
            do {
              if (plVar10 + -1 == plVar11) goto LAB_008441e8;
              plVar1 = (long *)(plVar11 + 1);
              plVar11 = (long *)(plVar11 + 1);
            } while (*plVar1 != *plVar12);
          }
          if (plVar11 == plVar10) goto LAB_008441e8;
          if ((Ref *)*plVar12 != (Ref *)0x0) {
            cocos2d_Ref_release((Ref *)*plVar12);
            plVar10 = (long *)plVar2[1];
          }
          sVar5 = (long)plVar10 - (long)(plVar11 + 1);
          if (sVar5 != 0) {
            memmove(plVar11,plVar11 + 1,sVar5);
          }
          plVar2[1] = (long)(plVar11 + ((long)sVar5 >> 3));
        }
        else {
          plVar11 = (long *)*plVar4;
          plVar10 = (long *)plVar4[1];
          if ((plVar11 != plVar10) && (*plVar11 != *plVar12)) {
            do {
              if (plVar10 + -1 == plVar11) goto LAB_0084414c;
              plVar1 = (long *)(plVar11 + 1);
              plVar11 = (long *)(plVar11 + 1);
            } while (*plVar1 != *plVar12);
          }
          if (plVar11 == plVar10) goto LAB_0084414c;
          if ((Ref *)*plVar12 != (Ref *)0x0) {
            cocos2d_Ref_release((Ref *)*plVar12);
            plVar10 = (long *)plVar4[1];
          }
          sVar5 = (long)plVar10 - (long)(plVar11 + 1);
          if (sVar5 != 0) {
            memmove(plVar11,plVar11 + 1,sVar5);
          }
          bVar6 = true;
          plVar4[1] = (long)(plVar11 + ((long)sVar5 >> 3));
          if (plVar2 != (long *)0x0) goto LAB_00844154;
LAB_008441e8:
          if (!bVar6) goto LAB_0084426c;
        }
        if (((plVar4 != (long *)0x0) && (*plVar4 == plVar4[1])) &&
           (puVar9 = (undefined8 *)plVar13[1], puVar9 != (undefined8 *)0x0)) {
          puVar9[1] = (undefined8)(*puVar9);
          puVar9 = (undefined8 *)plVar13[1];
          if (puVar9 != (undefined8 *)0x0) {
            pvVar8 = (void *)*puVar9;
            if (pvVar8 != (void *)0x0) {
              puVar9[1] = (undefined8)(pvVar8);
              lift_delete(pvVar8);
            }
            lift_delete(puVar9);
          }
          plVar13[1] = 0;
        }
        if (((plVar2 != (long *)0x0) && (*plVar2 == plVar2[1])) &&
           (puVar9 = (undefined8 *)*plVar13, puVar9 != (undefined8 *)0x0)) {
          puVar9[1] = (undefined8)(*puVar9);
          puVar9 = (undefined8 *)*plVar13;
          if (puVar9 != (undefined8 *)0x0) {
            pvVar8 = (void *)*puVar9;
            if (pvVar8 != (void *)0x0) {
              puVar9[1] = (undefined8)(pvVar8);
              lift_delete(pvVar8);
            }
            lift_delete(puVar9);
          }
          *plVar13 = 0;
        }
      }
      plVar12 = (long *)(plVar12 + 1);
    } while (plVar12 != plVar3);
    plVar12 = (long *)(*(long **)(((unsigned char *)self) + 0xf0));
  }
  *(long **)(((unsigned char *)self) + 0xf8) = plVar12;
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_cleanToRemovedListeners(0x744048UL, (void *)static_cast<void (*)(EventDispatcher *)>(&cocos2d_EventDispatcher_cleanToRemovedListeners));
