#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x8402b4

/* cocos2d_EventDispatcher_EventListenerVector_clear() */

void __thiscall cocos2d_EventDispatcher_EventListenerVector_clear(EventListenerVector *self)

{
  void *pvVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  if (puVar2 != (undefined8 *)0x0) {
    puVar2[1] = (undefined8)(*puVar2);
    puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
    if (puVar2 != (undefined8 *)0x0) {
      pvVar1 = (void *)*puVar2;
      if (pvVar1 != (void *)0x0) {
        puVar2[1] = (undefined8)(pvVar1);
        lift_delete(pvVar1);
      }
      lift_delete(puVar2);
    }
    *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  }
  puVar2 = (undefined8 *)(*(undefined8 **)self);
  if (puVar2 != (undefined8 *)0x0) {
    puVar2[1] = (undefined8)(*puVar2);
    puVar2 = (undefined8 *)(*(undefined8 **)self);
    if (puVar2 != (undefined8 *)0x0) {
      pvVar1 = (void *)*puVar2;
      if (pvVar1 != (void *)0x0) {
        puVar2[1] = (undefined8)(pvVar1);
        lift_delete(pvVar1);
      }
      lift_delete(puVar2);
    }
    *(undefined8 *)self = 0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_EventListenerVector_clear(0x7402b4UL, (void *)static_cast<void (*)(EventListenerVector *)>(&cocos2d_EventDispatcher_EventListenerVector_clear));
