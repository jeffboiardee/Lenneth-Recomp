#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x837530

/* cocos2d_PoolManager_getInstance() */

PoolManager * cocos2d_PoolManager_getInstance(void)

{
  long lVar1;
  undefined *puVar2;
  long lVar3;
  undefined8 *puVar4;
  void *pvVar5;
  AutoreleasePool *self;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_singleInstance_00bc3138, 0, 8);
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lVar3 = *(long *)lift_load(&PTR_s_singleInstance_00bc3138, 0, 8);
  if (lVar3 == 0) {
    puVar4 = (undefined8 *)(lift_new(0x18));
    if (puVar4 != (undefined8 *)0x0) {
      *puVar4 = (undefined8)(0);
      puVar4[1] = (undefined8)(0);
      puVar4[2] = (undefined8)(0);
                    /* try { // try from 00837580 to 00837587 has its CatchHandler @ 008375fc */
      pvVar5 = (decltype(pvVar5))lift_new(0x50);
      *puVar4 = (undefined8)(pvVar5);
      puVar4[1] = (undefined8)(pvVar5);
      puVar4[2] = (undefined8)((long)pvVar5 + 0x50);
    }
    *(undefined8 **)puVar2 = puVar4;
    self = (AutoreleasePool *)(lift_new(0x30));
                    /* try { // try from 008375a4 to 008375b3 has its CatchHandler @ 00837630 */
    lift_string_lift_string(((lift_string *)frame_50),"cocos2d autorelease pool");
                    /* try { // try from 008375b4 to 008375bf has its CatchHandler @ 00837618 */
    cocos2d_AutoreleasePool_AutoreleasePool(self,(void *)((lift_string *)frame_50));
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
    lVar3 = *(long *)puVar2;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (PoolManager *)lVar3;
}


static lift_fn_register lift_reg_cocos2d_PoolManager_getInstance(0x737530UL, (void *)static_cast<PoolManager *(*)()>(&cocos2d_PoolManager_getInstance));
