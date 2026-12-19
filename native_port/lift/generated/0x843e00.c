#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00843e00 @ 0x843e00

void FUN_00843e00(long *param_1,void *param_2) LIFT_C_LABEL("FUN_00843e00");
void FUN_00843e00(long *param_1,void *param_2)

{
  long *plVar1;
  long *plVar2;
  long *plVar3;
  long *plVar4;
  size_t sVar5;
  long lVar6;
  void *pvVar7;
  long *plVar8;
  undefined8 *puVar9;
  Ref *pRVar10;
  long *plVar11;
  long lVar12;
  
  lVar12 = *param_1;
  lVar6 = std::
          __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
          ::
          find<lift_string>
                    ((void
                      *)(lVar12 + 0x10),param_2);
  if (lVar6 != 0) {
    plVar11 = (long *)(*(long **)(lVar6 + 0x28));
    plVar2 = (long *)*plVar11;
    plVar3 = (long *)plVar11[1];
    if (plVar3 != (long *)0x0) {
      puVar9 = (undefined8 *)*plVar3;
      while (puVar9 != (undefined8 *)plVar3[1]) {
        pRVar10 = (Ref *)*puVar9;
        if (((unsigned char *)pRVar10)[0x60] == (unsigned char)0x0) {
          sVar5 = plVar3[1] - (long)(puVar9 + 1);
          if (sVar5 != 0) {
            memmove(puVar9,puVar9 + 1,sVar5);
          }
          plVar3[1] = (long)(puVar9 + ((long)sVar5 >> 3));
          plVar8 = (long *)(*(long **)(lVar12 + 0xf0));
          plVar4 = (long *)(*(long **)(lVar12 + 0xf8));
          if ((plVar8 != plVar4) && ((Ref *)*plVar8 != pRVar10)) {
            do {
              if (plVar4 + -1 == plVar8) goto LAB_00843edc;
              plVar1 = (long *)(plVar8 + 1);
              plVar8 = (long *)(plVar8 + 1);
            } while ((Ref *)*plVar1 != pRVar10);
          }
          if (plVar8 != plVar4) {
            sVar5 = (long)plVar4 - (long)(plVar8 + 1);
            if (sVar5 != 0) {
              memmove(plVar8,plVar8 + 1,sVar5);
            }
            *(long **)(lVar12 + 0xf8) = plVar8 + ((long)sVar5 >> 3);
          }
LAB_00843edc:
          if (pRVar10 != (Ref *)0x0) {
            cocos2d_Ref_release(pRVar10);
          }
        }
        else {
          puVar9 = (undefined8 *)(puVar9 + 1);
        }
      }
    }
    if (plVar2 != (long *)0x0) {
      puVar9 = (undefined8 *)*plVar2;
      while (puVar9 != (undefined8 *)plVar2[1]) {
        pRVar10 = (Ref *)*puVar9;
        if (((unsigned char *)pRVar10)[0x60] == (unsigned char)0x0) {
          sVar5 = plVar2[1] - (long)(puVar9 + 1);
          if (sVar5 != 0) {
            memmove(puVar9,puVar9 + 1,sVar5);
          }
          plVar2[1] = (long)(puVar9 + ((long)sVar5 >> 3));
          plVar8 = (long *)(*(long **)(lVar12 + 0xf0));
          plVar4 = (long *)(*(long **)(lVar12 + 0xf8));
          if ((plVar8 != plVar4) && ((Ref *)*plVar8 != pRVar10)) {
            do {
              if (plVar4 + -1 == plVar8) goto LAB_00843f98;
              plVar1 = (long *)(plVar8 + 1);
              plVar8 = (long *)(plVar8 + 1);
            } while ((Ref *)*plVar1 != pRVar10);
          }
          if (plVar8 != plVar4) {
            sVar5 = (long)plVar4 - (long)(plVar8 + 1);
            if (sVar5 != 0) {
              memmove(plVar8,plVar8 + 1,sVar5);
            }
            *(long **)(lVar12 + 0xf8) = plVar8 + ((long)sVar5 >> 3);
          }
LAB_00843f98:
          if (pRVar10 != (Ref *)0x0) {
            cocos2d_Ref_release(pRVar10);
          }
        }
        else {
          puVar9 = (undefined8 *)(puVar9 + 1);
        }
      }
    }
    if (((plVar3 != (long *)0x0) && (*plVar3 == plVar3[1])) &&
       (puVar9 = (undefined8 *)plVar11[1], puVar9 != (undefined8 *)0x0)) {
      puVar9[1] = (undefined8)(*puVar9);
      puVar9 = (undefined8 *)plVar11[1];
      if (puVar9 != (undefined8 *)0x0) {
        pvVar7 = (void *)*puVar9;
        if (pvVar7 != (void *)0x0) {
          puVar9[1] = (undefined8)(pvVar7);
          lift_delete(pvVar7);
        }
        lift_delete(puVar9);
      }
      plVar11[1] = 0;
    }
    if (((plVar2 != (long *)0x0) && (*plVar2 == plVar2[1])) &&
       (puVar9 = (undefined8 *)*plVar11, puVar9 != (undefined8 *)0x0)) {
      puVar9[1] = (undefined8)(*puVar9);
      puVar9 = (undefined8 *)*plVar11;
      if (puVar9 != (undefined8 *)0x0) {
        pvVar7 = (void *)*puVar9;
        if (pvVar7 != (void *)0x0) {
          puVar9[1] = (undefined8)(pvVar7);
          lift_delete(pvVar7);
        }
        lift_delete(puVar9);
      }
      *plVar11 = 0;
    }
  }
  return;
}


static lift_fn_register lift_reg_FUN_00843e00(0x743e00UL, (void *)static_cast<void (*)(long *, void *)>(&FUN_00843e00));
