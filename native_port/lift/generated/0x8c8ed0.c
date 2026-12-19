#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// shutdownFreeType @ 0x8c8ed0

/* cocos2d_FontFreeType_shutdownFreeType() */

void cocos2d_FontFreeType_shutdownFreeType(void)

{
  long lVar1;
  undefined8 *puVar2;
  undefined *puVar3;
  long lVar4;
  void *pvVar5;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR__FTInitialized_00bc58d8, 0, 8);
  if (PTR__FTInitialized_00bc58d8 != '\0') {
    FT_Done_FreeType(*(undefined8 *)lift_load(&PTR__FTlibrary_00bc3240, 0, 8));
    lVar1 = (decltype(lVar1))lift_load(&DAT_00d8a218, 0, 8);
    puVar2 = (decltype(puVar2))lift_load(&DAT_00d8a220, 0, 8);
    if ((*(int64_t *)&DAT_00d8a228) != 0) {
      while (DAT_00d8a218 = lVar1, puVar2 != (void *)0x0) {
        pvVar5 = (void *)*puVar2;
        cocos2d_Data_dtor((Data *)(puVar2 + 5));
        if ((*(byte *)(puVar2 + 2) & 1) != 0) {
          lift_delete((void *)puVar2[4]);
        }
        lift_delete(puVar2);
        lVar1 = (decltype(lVar1))lift_load(&DAT_00d8a218, 0, 8);
        puVar2 = (undefined8 *)(pvVar5);
      }
      *(uint64_t *)&DAT_00d8a220 = (uint64_t)((undefined8 *)0x0);
      if (lVar1 != 0) {
        lVar4 = 0;
        do {
          *(undefined8 *)(lift_load(&DAT_00d8a210, 0, 8) + lVar4 * 8) = 0;
          lVar4 = lVar4 + 1;
        } while (lVar1 != lVar4);
      }
      *(uint64_t *)&DAT_00d8a228 = (uint64_t)(0);
    }
    *puVar3 = 0;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_FontFreeType_shutdownFreeType(0x7c8ed0UL, (void *)static_cast<void (*)()>(&cocos2d_FontFreeType_shutdownFreeType));
