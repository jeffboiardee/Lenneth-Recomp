#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeTexture @ 0x8896f4

/* cocos2d_TextureCache_removeTexture(cocos2d::Texture2D*) */

void __thiscall cocos2d_TextureCache_removeTexture(TextureCache *self,Texture2D *param_1)

{
  long lVar1;
  void *pvVar2;
  long *plVar3;
  void *local_50 [2];
  char local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (param_1 != (Texture2D *)0x0) {
    for (plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x140)); plVar3 != (long *)0x0; plVar3 = (long *)*plVar3) {
      if ((Ref *)plVar3[5] == (Ref *)param_1) {
        cocos2d_Ref_release((Ref *)plVar3[5]);
        std::
        __hash_table<std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Texture2D*>>>
        ::remove(local_50,((unsigned char *)self) + 0x130,plVar3);
        pvVar2 = local_50[0];
        local_50[0] = (void *)0x0;
        if (pvVar2 != (void *)0x0) {
          if ((local_40 != '\0') && ((*(byte *)((long)pvVar2 + 0x10) & 1) != 0)) {
            lift_delete(*(void **)((long)pvVar2 + 0x20));
          }
          lift_delete(pvVar2);
        }
        break;
      }
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureCache_removeTexture(0x7896f4UL, (void *)static_cast<void (*)(TextureCache *, Texture2D *)>(&cocos2d_TextureCache_removeTexture));
