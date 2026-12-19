#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeEventListenersForListenerID @ 0x844400

/* cocos2d_EventDispatcher_removeEventListenersForListenerID(lift_string const&) */

void __thiscall
cocos2d_EventDispatcher_removeEventListenersForListenerID(EventDispatcher *self,void *param_1)

{
  size_t sVar1;
  byte bVar2;
  alignas(8) unsigned char bVar3[0x18];
  size_t sVar4;
  long lVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  void *pvVar9;
  void *__s2;
  ulong uVar10;
  void *pbVar11;
  long *__dest;
  EventListenerVector *this_00;
  long *plVar12;
  undefined8 *__dest_00;
  undefined8 *puVar13;
  undefined8 *puVar14;
  EventListener *pEVar15;
  void *local_80 [2];
  char local_70;
  long local_68;
  
  lVar5 = tpidr_el0;
  local_68 = *(long *)(lVar5 + 0x28);
  lVar7 = std::
          __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x10),param_1);
  if (lVar7 != 0) {
    this_00 = (EventListenerVector *)(*(EventListenerVector **)(lVar7 + 0x28));
    puVar14 = (undefined8 *)(*(undefined8 **)this_00);
    puVar13 = (undefined8 *)(*(undefined8 **)(((unsigned char *)this_00) + 8));
    if (puVar13 != (undefined8 *)0x0) {
      __dest_00 = (undefined8 *)*puVar13;
      while ((undefined8 *)puVar13[1] != __dest_00) {
        pEVar15 = (EventListener *)*__dest_00;
        ((unsigned char *)pEVar15)[0x60] = (unsigned char)0x0;
        if (*(Node **)(((unsigned char *)pEVar15) + 0x68) != (Node *)0x0) {
          cocos2d_EventDispatcher_dissociateNodeAndEventListener(self,*(Node **)(((unsigned char *)pEVar15) + 0x68),pEVar15);
          *(undefined8 *)(((unsigned char *)pEVar15) + 0x68) = 0;
        }
        if (*(int *)(((unsigned char *)self) + 0x120) == 0) {
          sVar4 = puVar13[1] - (long)(__dest_00 + 1);
          if (sVar4 != 0) {
            memmove(__dest_00,__dest_00 + 1,sVar4);
          }
          puVar13[1] = (undefined8)(__dest_00 + ((long)sVar4 >> 3));
          if (pEVar15 != (EventListener *)0x0) {
            cocos2d_Ref_release((Ref *)pEVar15);
          }
        }
        else {
          __dest_00 = (undefined8 *)(__dest_00 + 1);
        }
      }
    }
    if (puVar14 != (undefined8 *)0x0) {
      puVar13 = (undefined8 *)*puVar14;
      while ((undefined8 *)puVar14[1] != puVar13) {
        pEVar15 = (EventListener *)*puVar13;
        ((unsigned char *)pEVar15)[0x60] = (unsigned char)0x0;
        if (*(Node **)(((unsigned char *)pEVar15) + 0x68) != (Node *)0x0) {
          cocos2d_EventDispatcher_dissociateNodeAndEventListener(self,*(Node **)(((unsigned char *)pEVar15) + 0x68),pEVar15);
          *(undefined8 *)(((unsigned char *)pEVar15) + 0x68) = 0;
        }
        if (*(int *)(((unsigned char *)self) + 0x120) == 0) {
          sVar4 = puVar14[1] - (long)(puVar13 + 1);
          if (sVar4 != 0) {
            memmove(puVar13,puVar13 + 1,sVar4);
          }
          puVar14[1] = (undefined8)(puVar13 + ((long)sVar4 >> 3));
          if (pEVar15 != (EventListener *)0x0) {
            cocos2d_Ref_release((Ref *)pEVar15);
          }
        }
        else {
          puVar13 = (undefined8 *)(puVar13 + 1);
        }
      }
    }
    lVar8 = std::
            __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
            ::
            find<lift_string>
                      ((void
                        *)(((unsigned char *)self) + 0x38),param_1);
    if (lVar8 != 0) {
      std::
      __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
      ::remove(local_80,(void
                         *)(((unsigned char *)self) + 0x38),lVar8);
      pvVar9 = local_80[0];
      local_80[0] = (void *)0x0;
      if (pvVar9 != (void *)0x0) {
        if ((local_70 != '\0') && ((*(byte *)((long)pvVar9 + 0x10) & 1) != 0)) {
          lift_delete(*(void **)((long)pvVar9 + 0x20));
        }
        lift_delete(pvVar9);
      }
    }
    if (*(int *)(((unsigned char *)self) + 0x120) == 0) {
      EventListenerVector_clear(this_00);
      if (this_00 != (EventListenerVector *)0x0) {
        puVar14 = (undefined8 *)(*(undefined8 **)(((unsigned char *)this_00) + 8));
        if (puVar14 != (undefined8 *)0x0) {
          pvVar9 = (void *)*puVar14;
          if (pvVar9 != (void *)0x0) {
            puVar14[1] = (undefined8)(pvVar9);
            lift_delete(pvVar9);
          }
          lift_delete(puVar14);
        }
        puVar14 = (undefined8 *)(*(undefined8 **)this_00);
        *(undefined8 *)(((unsigned char *)this_00) + 8) = 0;
        if (puVar14 != (undefined8 *)0x0) {
          pvVar9 = (void *)*puVar14;
          if (pvVar9 != (void *)0x0) {
            puVar14[1] = (undefined8)(pvVar9);
            lift_delete(pvVar9);
          }
          lift_delete(puVar14);
        }
        lift_delete(this_00);
      }
      std::
      __hash_table<std::__hash_value_type<lift_string,EventListenerVector*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,EventListenerVector*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,EventListenerVector*>>>
      ::remove(local_80,(void
                         *)(((unsigned char *)self) + 0x10),lVar7);
      pvVar9 = local_80[0];
      local_80[0] = (void *)0x0;
      if (pvVar9 != (void *)0x0) {
        if ((local_70 != '\0') && ((*(byte *)((long)pvVar9 + 0x10) & 1) != 0)) {
          lift_delete(*(void **)((long)pvVar9 + 0x20));
        }
        lift_delete(pvVar9);
      }
    }
  }
  __dest = (long *)(*(long **)(((unsigned char *)self) + 0xd8));
  plVar12 = (long *)(*(long **)(((unsigned char *)self) + 0xe0));
  if (plVar12 != __dest) {
    do {
      lVar7 = *__dest;
      bVar2 = *(byte *)(lVar7 + 0x48);
      lift_store(&bVar3, (uint64_t)(*(uint64_t *)param_1));
      uVar10 = (ulong)(bVar2 >> 1);
      sVar4 = uVar10;
      if ((bVar2 & 1) != 0) {
        sVar4 = *(size_t *)(lVar7 + 0x50);
      }
      sVar1 = (ulong)((byte)lift_load(&bVar3, 0, 1) >> 1);
      if (((byte)lift_load(&bVar3, 0, 1) & 1) != 0) {
        sVar1 = *(size_t *)((char *)param_1 + 8);
      }
      if (sVar4 == sVar1) {
        pvVar9 = *(void **)(lVar7 + 0x58);
        if ((bVar2 & 1) == 0) {
          pvVar9 = (void *)(lVar7 + 0x49);
        }
        __s2 = (void *)((char *)param_1 + 1);
        if (((byte)lift_load(&bVar3, 0, 1) & 1) != 0) {
          __s2 = (void *)(*(void **)((char *)param_1 + 0x10));
        }
        if ((bVar2 & 1) == 0) {
          if (sVar4 != 0) {
            pbVar11 = (void *)(lVar7 + 0x49);
            do {
              if (*pbVar11 != *__s2) goto LAB_00844648;
              uVar10 = uVar10 - 1;
              pbVar11 = (void *)((char *)pbVar11 + 1);
              __s2 = (void *)((char *)__s2 + 1);
            } while (uVar10 != 0);
          }
        }
        else if ((sVar4 != 0) && (iVar6 = memcmp(pvVar9,__s2,sVar4), iVar6 != 0)) goto LAB_00844648;
        *(undefined1 *)(lVar7 + 0x60) = 0;
        if ((Ref *)*__dest != (Ref *)0x0) {
          cocos2d_Ref_release((Ref *)*__dest);
        }
        sVar4 = *(long *)(((unsigned char *)self) + 0xe0) - (long)(__dest + 1);
        if (sVar4 != 0) {
          memmove(__dest,__dest + 1,sVar4);
        }
        plVar12 = (long *)(__dest + ((long)sVar4 >> 3));
        *(long **)(((unsigned char *)self) + 0xe0) = plVar12;
      }
      else {
LAB_00844648:
        __dest = (long *)(__dest + 1);
      }
    } while (plVar12 != __dest);
  }
  if (*(long *)(lVar5 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_removeEventListenersForListenerID(0x744400UL, (void *)static_cast<void (*)(EventDispatcher *, void *)>(&cocos2d_EventDispatcher_removeEventListenersForListenerID));
