#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addImage @ 0x8892a4

/* cocos2d_TextureCache_addImage(cocos2d::Image*, lift_string const&) */

Texture2D * __thiscall
cocos2d_TextureCache_addImage(TextureCache *self,Image *param_1,void *param_2)

{
  long lVar1;
  long lVar2;
  Texture2D *this_00;
    alignas(8) unsigned char frame_68[0x18];
  Texture2D *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  lVar2 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Texture2D*>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x130),param_2);
  if (lVar2 == 0) {
    this_00 = (Texture2D *)(lift_new(0x70));
    if (this_00 == (Texture2D *)0x0) {
      cocos2d_Texture2D_initWithImage((Texture2D *)0x0,param_1);
    }
    else {
                    /* try { // try from 00889304 to 0088930b has its CatchHandler @ 008893d0 */
      cocos2d_Texture2D_Texture2D(this_00);
      cocos2d_Texture2D_initWithImage(this_00,param_1);
      lift_string_basic_string(((lift_string *)frame_68),param_2);
                    /* try { // try from 00889328 to 00889337 has its CatchHandler @ 008893b4 */
      local_50 = (Texture2D *)(this_00);
      std::
      __hash_table<std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Texture2D*>>>
      ::
      __emplace_unique_key_args<lift_string,std::pair<lift_string,cocos2d::Texture2D*>>
                ((void
                  *)(((unsigned char *)self) + 0x130),(void *)((lift_string *)frame_68),(pair_conflict *)((lift_string *)frame_68));
      if (((byte)((unsigned char *)frame_68)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_68 + 0x10))));
      }
      cocos2d_Ref_retain((Ref *)this_00);
      cocos2d_Ref_autorelease((Ref *)this_00);
    }
  }
  else {
    this_00 = (Texture2D *)(*(Texture2D **)(lVar2 + 0x28));
  }
  lVar2 = (decltype(lVar2))cocos2d_VolatileTextureMgr_findVolotileTexture(this_00);
  cocos2d_Ref_retain((Ref *)param_1);
  *(Image **)(lVar2 + 8) = param_1;
  *(undefined4 *)(lVar2 + 0x10) = 4;
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return this_00;
}


