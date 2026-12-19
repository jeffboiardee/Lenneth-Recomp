#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// purgeCachedData @ 0x8c2d8c

/* cocos2d_FontAtlasCache_purgeCachedData() */

void cocos2d_FontAtlasCache_purgeCachedData(void)

{
  long lVar1;
  undefined8 *puVar2;
  undefined *puVar3;
  long lVar4;
  long lVar5;
  long *plVar6;
  void *pvVar7;
  void *pvVar8;
  void *local_60 [2];
  undefined8 *local_50;
  long local_38;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR__atlasMap_00bc4130, 0, 8);
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  std::
  unordered_map<lift_string,cocos2d::FontAtlas*,std::hash<lift_string>,std::equal_to<lift_string>,std::allocator<std::pair<const lift_string,cocos2d::FontAtlas*>>>
  ::unordered_map((unordered_map<lift_string,cocos2d::FontAtlas*,std::hash<lift_string>,std::equal_to<lift_string>,std::allocator<std::pair<const lift_string,cocos2d::FontAtlas*>>>
                   *)local_60,(unordered_map *)lift_load(&PTR__atlasMap_00bc4130, 0, 8));
  for (plVar6 = (long *)(local_50); plVar6 != (long *)0x0; plVar6 = (long *)*plVar6) {
                    /* try { // try from 008c2dcc to 008c2dcf has its CatchHandler @ 008c2ea8 */
    cocos2d_FontAtlas_purgeTexturesAtlas((FontAtlas *)plVar6[5]);
  }
  pvVar8 = local_60[0];
  puVar2 = (undefined8 *)(local_50);
  if (*(long *)(puVar3 + 0x18) != 0) {
    puVar2 = (undefined8 *)(*(void **)(puVar3 + 0x10));
    while (puVar2 != (void *)0x0) {
      pvVar8 = (void *)*puVar2;
      if ((*(byte *)(puVar2 + 2) & 1) != 0) {
        lift_delete((void *)puVar2[4]);
      }
      lift_delete(puVar2);
      puVar2 = (undefined8 *)(pvVar8);
    }
    lVar4 = *(long *)(puVar3 + 8);
    *(undefined8 *)(puVar3 + 0x10) = 0;
    if (lVar4 != 0) {
      lVar5 = 0;
      do {
        *(undefined8 *)(*(long *)puVar3 + lVar5 * 8) = 0;
        lVar5 = lVar5 + 1;
      } while (lVar4 != lVar5);
    }
    *(undefined8 *)(puVar3 + 0x18) = 0;
    pvVar8 = local_60[0];
    puVar2 = (undefined8 *)(local_50);
  }
  while (puVar2 != (void *)0x0) {
    pvVar7 = (void *)*puVar2;
    local_60[0] = (uint64_t)(uintptr_t)pvVar8;
    if ((*(byte *)(puVar2 + 2) & 1) != 0) {
      lift_delete((void *)puVar2[4]);
    }
    lift_delete(puVar2);
    pvVar8 = local_60[0];
    puVar2 = (undefined8 *)(pvVar7);
  }
  local_60[0] = (void *)0x0;
  if (pvVar8 != (void *)0x0) {
    lift_delete(pvVar8);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_FontAtlasCache_purgeCachedData(0x7c2d8cUL, (void *)static_cast<void (*)()>(&cocos2d_FontAtlasCache_purgeCachedData));
