#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Configuration @ 0x837e10

/* cocos2d_Configuration_Configuration() */

void __thiscall cocos2d_Configuration_Configuration(Configuration *self)

{
  long lVar1;
  undefined *puVar2;
  EventCustom *this_00;
    alignas(8) unsigned char frame_60[0x18];
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  cocos2d_Ref_Ref((Ref *)self);
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc26d0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0x100000001;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0x100000001;
  *(undefined **)self = puVar2 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x14) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1b) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = 0x3f800000;
  this_00 = (EventCustom *)(lift_new(0x40));
  if (this_00 == (EventCustom *)0x0) {
    *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  }
  else {
                    /* try { // try from 00837ea0 to 00837ea7 has its CatchHandler @ 00837f14 */
    lift_string_lift_string(((lift_string *)frame_60),*(char **)lift_load(&PTR_CONFIG_FILE_LOADED_00bc5818, 0, 8));
                    /* try { // try from 00837ea8 to 00837eb3 has its CatchHandler @ 00837efc */
    cocos2d_EventCustom_EventCustom(this_00,(void *)((lift_string *)frame_60));
    *(EventCustom **)(((unsigned char *)self) + 0x68) = this_00;
    if (((byte)((unsigned char *)frame_60)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_60 + 0x10))));
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Configuration_Configuration(0x737e10UL, (void *)static_cast<void (*)(Configuration *)>(&cocos2d_Configuration_Configuration));
