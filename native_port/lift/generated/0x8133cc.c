#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCameras @ 0x8133cc

/* cocos2d_Scene_getCameras() */

Scene * __thiscall cocos2d_Scene_getCameras(Scene *self)

{
  long lVar1;
  undefined *puVar2;
  void *pvVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  ulong uVar7;
  ulong uVar8;
  undefined1 *local_60;
  long local_58;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_nothrow_00bc58f0, 0, 8);
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if (((byte *)self)[0x2e0] != (byte)0x0) {
    lVar5 = *(long *)(((unsigned char *)self) + 0x2c0);
    lVar6 = *(long *)(((unsigned char *)self) + 0x2c8);
    local_60 = (undefined1 *)(lift_code_addr(LAB_008134e0));
    lVar4 = lVar6 - lVar5;
    uVar7 = lVar4 >> 3;
    if (lVar4 < 0x401) {
      pvVar3 = (void *)0x0;
      uVar8 = 0;
    }
    else {
      uVar8 = uVar7;
      if (0xffffffffffffffe < (long)uVar7) {
        uVar8 = 0xfffffffffffffff;
      }
      do {
        pvVar3 = (decltype(pvVar3))lift_new(uVar8 << 3);
        if (pvVar3 != (void *)0x0) goto LAB_00813468;
        uVar8 = uVar8 >> 1;
      } while (uVar8 != 0);
      pvVar3 = (void *)0x0;
    }
LAB_00813468:
                    /* try { // try from 00813468 to 00813483 has its CatchHandler @ 008134c8 */
    lift_stable_sort_pointers<cocos2d::Camera>(lVar5, lVar6, &local_60);
    if (pvVar3 != (void *)0x0) {
      lift_delete(pvVar3);
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x2e0) = 0x0;
  }
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (Scene *)(((unsigned char *)self) + 0x2c0);
}


static lift_fn_register lift_reg_cocos2d_Scene_getCameras(0x7133ccUL, (void *)static_cast<Scene * (*)(Scene *)>(&cocos2d_Scene_getCameras));
