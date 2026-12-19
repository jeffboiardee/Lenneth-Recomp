#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// EventCustom @ 0x83ff2c

/* lift_c_cocos2d_EventCustom_EventCustom(lift_string const&) */

void __thiscall cocos2d_EventCustom_EventCustom(EventCustom *self,void *param_1) LIFT_C_LABEL("cocos2d_EventCustom_EventCustom");
/* lift_c_cocos2d_EventCustom_EventCustom(lift_string const&) */

void __thiscall cocos2d_EventCustom_EventCustom(EventCustom *self,void *param_1)

{
  undefined *puVar1;
  
  cocos2d_Event_Event((Event *)self,6);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc43c0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 0083ff60 to 0083ff67 has its CatchHandler @ 0083ff74 */
  lift_string_basic_string((lift_string *)
               (((unsigned char *)self) + 0x28),param_1);
  return;
}

static lift_fn_register lift_reg_cocos2d_EventCustom_EventCustom_73ff2c(0x73ff2cUL, (void *)static_cast<void (*)(EventCustom *, void *)>(&cocos2d_EventCustom_EventCustom));
