#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~GLProgramState @ 0x8735a8

/* cocos2d_GLProgramState_dtor() */

void __thiscall cocos2d_GLProgramState_dtor(GLProgramState *self)

{
  undefined8 *puVar1;
  long lVar2;
  void *pvVar3;
  long *plVar4;
  code *pcVar5;
  long *plVar6;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2728) + 0x10;
                    /* try { // try from 008735cc to 008735e7 has its CatchHandler @ 008737d0 */
  lVar2 = (decltype(lVar2))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_removeEventListener(*(EventDispatcher **)(lVar2 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0xf0));
  if (*(Ref **)(((unsigned char *)self) + 0xb8) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0xb8));
  }
  puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0xd8));
  while (puVar1 != (void *)0x0) {
    pvVar3 = (void *)*puVar1;
    if ((*(byte *)(puVar1 + 5) & 1) != 0) {
      lift_delete((void *)puVar1[7]);
    }
    if ((*(byte *)(puVar1 + 2) & 1) != 0) {
      lift_delete((void *)puVar1[4]);
    }
    lift_delete(puVar1);
    puVar1 = (undefined8 *)(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 200);
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  if (pvVar3 != (void *)0x0) {
    lift_delete(pvVar3);
  }
  puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x98));
  while (puVar1 != (void *)0x0) {
    pvVar3 = (void *)*puVar1;
    if ((*(byte *)(puVar1 + 2) & 1) != 0) {
      lift_delete((void *)puVar1[4]);
    }
    lift_delete(puVar1);
    puVar1 = (undefined8 *)(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x88);
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  if (pvVar3 != (void *)0x0) {
    lift_delete(pvVar3);
  }
  puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x70));
  while (puVar1 != (void *)0x0) {
    pvVar3 = (void *)*puVar1;
    if ((*(char *)(puVar1 + 6) != '\0') && (plVar6 = (long *)puVar1[7], plVar6 != (long *)0x0)) {
      plVar4 = (long *)plVar6[4];
      if (plVar6 == plVar4) {
        pcVar5 = (code *)(*(void **)(*plVar4 + 0x20));
LAB_008736d4:
        /* NOTE: hand-fixed: std::function __base::destroy/destroy_deallocate take the functor (x0 = __f_) */
        ((void (*)(long *))lift_resolve((unsigned long)pcVar5))(plVar4);
      }
      else if (plVar4 != (long *)0x0) {
        pcVar5 = (code *)(*(void **)(*plVar4 + 0x28));
        goto LAB_008736d4;
      }
      lift_delete(plVar6);
    }
    if ((*(byte *)(puVar1 + 2) & 1) != 0) {
      lift_delete((void *)puVar1[4]);
    }
    lift_delete(puVar1);
    puVar1 = (undefined8 *)(pvVar3);
  }
  pvVar3 = *(void **)(((unsigned char *)self) + 0x60);
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  if (pvVar3 != (void *)0x0) {
    lift_delete(pvVar3);
  }
  puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x48));
  do {
    if (puVar1 == (void *)0x0) {
      pvVar3 = *(void **)(((unsigned char *)self) + 0x38);
      *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
      if (pvVar3 != (void *)0x0) {
        lift_delete(pvVar3);
      }
      puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x20));
      while (puVar1 != (void *)0x0) {
        pvVar3 = (void *)*puVar1;
        if ((*(byte *)(puVar1 + 2) & 1) != 0) {
          lift_delete((void *)puVar1[4]);
        }
        lift_delete(puVar1);
        puVar1 = (undefined8 *)(pvVar3);
      }
      pvVar3 = *(void **)(((unsigned char *)self) + 0x10);
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      if (pvVar3 != (void *)0x0) {
        lift_delete(pvVar3);
      }
      cocos2d_Ref_dtor((Ref *)self);
      return;
    }
    pvVar3 = (void *)*puVar1;
    if ((*(int *)(puVar1 + 5) == 2) && (plVar6 = (long *)puVar1[6], plVar6 != (long *)0x0)) {
      plVar4 = (long *)plVar6[4];
      if (plVar6 == plVar4) {
        pcVar5 = (code *)(*(void **)(*plVar4 + 0x20));
LAB_00873718:
        /* NOTE: hand-fixed: std::function __base::destroy/destroy_deallocate take the functor (x0 = __f_) */
        ((void (*)(long *))lift_resolve((unsigned long)pcVar5))(plVar4);
      }
      else if (plVar4 != (long *)0x0) {
        pcVar5 = (code *)(*(void **)(*plVar4 + 0x28));
        goto LAB_00873718;
      }
      lift_delete(plVar6);
    }
    lift_delete(puVar1);
    puVar1 = (undefined8 *)(pvVar3);
  } while( true );
}



/* NOTE: hand-added registration (the lifter omitted it; D1 and D2 share this address). */
static lift_fn_register lift_reg_cocos2d_GLProgramState_dtor_d2(0x7735a8UL, reinterpret_cast<void *>(static_cast<void (*)(GLProgramState *)>(&cocos2d_GLProgramState_dtor)));
