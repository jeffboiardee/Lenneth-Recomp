#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x84abec

/* lift_c_cocos2d_EventListenerCustom_create(lift_string const&, std::function<void
   (cocos2d::EventCustom*)> const&) */

EventListener * cocos2d_EventListenerCustom_create(void *param_1,function *param_2) LIFT_C_LABEL("cocos2d_EventListenerCustom_create");
/* lift_c_cocos2d_EventListenerCustom_create(lift_string const&, std::function<void
   (cocos2d::EventCustom*)> const&) */

EventListener * cocos2d_EventListenerCustom_create(void *param_1,function *param_2)

{
  EventListener *self;
  ulong uVar1;
  
  self = (EventListener *)(lift_new(0xb0));
  if (self != (EventListener *)0x0) {
                    /* try { // try from 0084ac1c to 0084ac23 has its CatchHandler @ 0084ac80 */
    cocos2d_EventListener_EventListener(self);
    *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc20c8) + 0x10;
    *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
    uVar1 = (decltype(uVar1))cocos2d_EventListenerCustom_init((EventListenerCustom *)self,param_1,param_2);
    if ((uVar1 & 1) == 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
      self = (EventListener *)0x0;
    }
    else {
      cocos2d_Ref_autorelease((Ref *)self);
    }
  }
  return self;
}

static lift_fn_register lift_reg_cocos2d_EventListenerCustom_create_74abec(0x74abecUL, (void *)static_cast<EventListener * (*)(void *, function *)>(&cocos2d_EventListenerCustom_create));
