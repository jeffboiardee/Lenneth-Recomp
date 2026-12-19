#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// purgeTexturesAtlas @ 0x8c1264

/* cocos2d_FontAtlas_purgeTexturesAtlas() */

void __thiscall cocos2d_FontAtlas_purgeTexturesAtlas(FontAtlas *self)

{
  long lVar1;
  long lVar2;
  EventDispatcher *this_00;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x70) != 0) {
    cocos2d_FontAtlas_reset(self);
    lVar2 = (decltype(lVar2))cocos2d_Director_getInstance();
    this_00 = (EventDispatcher *)(*(EventDispatcher **)(lVar2 + 0xb0));
    lift_string_lift_string(((lift_string *)frame_50),*(char **)lift_load(&PTR_CMD_PURGE_FONTATLAS_00bc4e28, 0, 8));
                    /* try { // try from 008c12b0 to 008c12bf has its CatchHandler @ 008c1330 */
    cocos2d_EventDispatcher_dispatchCustomEvent(this_00,(void *)((lift_string *)frame_50),self);
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
    lift_string_lift_string(((lift_string *)frame_50),*(char **)lift_load(&PTR_CMD_RESET_FONTATLAS_00bc4010, 0, 8));
                    /* try { // try from 008c12e4 to 008c12f3 has its CatchHandler @ 008c132c */
    cocos2d_EventDispatcher_dispatchCustomEvent(this_00,(void *)((lift_string *)frame_50),self);
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_FontAtlas_purgeTexturesAtlas(0x7c1264UL, (void *)static_cast<void (*)(FontAtlas *)>(&cocos2d_FontAtlas_purgeTexturesAtlas));
