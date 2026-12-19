#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// restartDirector @ 0x83e294

/* cocos2d_Director_restartDirector() */

void __thiscall cocos2d_Director_restartDirector(Director *self)

{
  long lVar1;
  TextureCache *this_00;
  PoolManager *this_01;
  AutoreleasePool *this_02;
  code *pcVar2;
    alignas(8) unsigned char frame_70[0x28];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Director_reset(self);
  cocos2d_RenderState_initialize();
  this_00 = (TextureCache *)(lift_new(0x158));
  if (this_00 != (TextureCache *)0x0) {
                    /* try { // try from 0083e2d8 to 0083e2df has its CatchHandler @ 0083e384 */
    cocos2d_TextureCache_TextureCache(this_00);
  }
  *(TextureCache **)(((unsigned char *)self) + 0xf8) = this_00;
  (*((void **)((char *)frame_70 + 0x8))) = *(void **)(((unsigned char *)self) + 0xa8);
  (*((undefined **)((char *)frame_70 + 0x0))) = (*(unsigned char **)&PTR_vtable_00bc5e50) + 0x10;
  (*((long **)((char *)frame_70 + 0x20))) = (long *)((undefined **)((char *)frame_70 + 0x0));
                    /* try { // try from 0083e30c to 0083e317 has its CatchHandler @ 0083e3a0 */
  cocos2d_Scheduler_schedulePerFrame(*(Scheduler **)(((unsigned char *)self) + 0xa0),(function *)((undefined **)((char *)frame_70 + 0x0)),(*((void **)((char *)frame_70 + 0x8))),
             *(int *)lift_load(&PTR_PRIORITY_SYSTEM_00bc1370, 0, 8),false);
  if (((undefined **)((char *)frame_70 + 0x0)) == (undefined **)(*((long **)((char *)frame_70 + 0x20)))) {
    pcVar2 = (code *)(*(void **)(*((unsigned char *)(*((long **)((char *)frame_70 + 0x20)))) + 0x20));
  }
  else {
    if ((*((long **)((char *)frame_70 + 0x20))) == (long *)0x0) goto LAB_0083e340;
    pcVar2 = (code *)(*(void **)(*((unsigned char *)(*((long **)((char *)frame_70 + 0x20)))) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_0083e340:
  this_01 = (PoolManager *)cocos2d_PoolManager_getInstance();
  this_02 = (AutoreleasePool *)cocos2d_PoolManager_getCurrentPool(this_01);
  cocos2d_AutoreleasePool_clear(this_02);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x28), self);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_restartDirector(0x73e294UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_restartDirector));
