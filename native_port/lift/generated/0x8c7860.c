#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// purgeCachedData @ 0x8c7860

/* cocos2d_FontFNT_purgeCachedData() */

void cocos2d_FontFNT_purgeCachedData(void)

{
  undefined8 *puVar1;
  Map<lift_string,cocos2d::BMFontConfiguration*>
  *pMVar2;
  void *pvVar3;
  
  if ((*(int64_t *)&DAT_00d8a1f8) !=
      (Map<lift_string,cocos2d::BMFontConfiguration*>
       *)0x0) {
    Map<lift_string,cocos2d::BMFontConfiguration*>
    ::clear(lift_load_arg(&DAT_00d8a1f8));
    pMVar2 = (decltype(pMVar2))lift_load(&DAT_00d8a1f8, 0, 8);
    if ((*(int64_t *)&DAT_00d8a1f8) !=
        (Map<lift_string,cocos2d::BMFontConfiguration*>
         *)0x0) {
                    /* try { // try from 008c7888 to 008c788f has its CatchHandler @ 008c78f0 */
      Map<lift_string,cocos2d::BMFontConfiguration*>
      ::clear(lift_load_arg(&DAT_00d8a1f8));
      puVar1 = (undefined8 *)(*(void **)(pMVar2 + 0x10));
      while (puVar1 != (void *)0x0) {
        pvVar3 = (void *)*puVar1;
        if ((*(byte *)(puVar1 + 2) & 1) != 0) {
          lift_delete((void *)puVar1[4]);
        }
        lift_delete(puVar1);
        puVar1 = (undefined8 *)(pvVar3);
      }
      pvVar3 = *(void **)pMVar2;
      *(undefined8 *)pMVar2 = 0;
      if (pvVar3 != (void *)0x0) {
        lift_delete(pvVar3);
      }
      lift_delete(pMVar2);
    }
    DAT_00d8a1f8 = (Map<lift_string,cocos2d::BMFontConfiguration*>
                    *)0x0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_FontFNT_purgeCachedData(0x7c7860UL, (void *)static_cast<void (*)()>(&cocos2d_FontFNT_purgeCachedData));
