#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeTextureForKey @ 0x8897a4

/* cocos2d_TextureCache_removeTextureForKey(lift_string const&) */

void __thiscall cocos2d_TextureCache_removeTextureForKey(TextureCache *self,void *param_1)

{
  void
  *this_00;
  long lVar1;
  void *pvVar2;
  long lVar3;
  long *plVar4;
    alignas(8) unsigned char frame_70[0x18];
  void *local_50;
  undefined8 uStack_48;
  char local_40;
  undefined7 uStack_3f;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_string_basic_string((lift_string *)
               ((void **)((char *)frame_70 + 0x0)),param_1);
  this_00 = (void
             *)(((unsigned char *)self) + 0x130);
                    /* try { // try from 008897d8 to 008897e3 has its CatchHandler @ 008898dc */
  lVar3 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Texture2D*>>>
          ::
          find<lift_string>
                    (this_00,(void *)((void **)((char *)frame_70 + 0x0)));
  if (lVar3 == 0) {
                    /* try { // try from 008897ec to 00889803 has its CatchHandler @ 008898d8 */
    plVar4 = (long *)cocos2d_FileUtils_getInstance();
    lift_icall((void *)(*plVar4 + 0x40), &local_50,plVar4,param_1);
    if (((byte)(*((void **)((char *)frame_70 + 0x0)))._0_1_ & 1) != 0) {
      *(*((undefined1 **)((char *)frame_70 + 0x10))) = 0;
      (*((undefined8 *)((char *)frame_70 + 0x8))) = 0;
      if (((byte)(*((void **)((char *)frame_70 + 0x0)))._0_1_ & 1) != 0) {
        lift_delete((*((undefined1 **)((char *)frame_70 + 0x10))));
      }
    }
    (*((undefined1 **)((char *)frame_70 + 0x10))) = (undefined1 *)lift_load(&local_40, 0, 8);
    (*((undefined8 *)((char *)frame_70 + 0x8))) = uStack_48;
    (*((void **)((char *)frame_70 + 0x0))) = local_50;
                    /* try { // try from 00889844 to 0088984f has its CatchHandler @ 008898d4 */
    lVar3 = std::
            __hash_table<std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Texture2D*>>>
            ::
            find<lift_string>
                      (this_00,(void *)((void **)((char *)frame_70 + 0x0)));
    if (lVar3 == 0) goto LAB_0088989c;
  }
                    /* try { // try from 0088985c to 0088985f has its CatchHandler @ 008898dc */
  cocos2d_Ref_release(*(Ref **)(lVar3 + 0x28));
  std::
  __hash_table<std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Texture2D*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Texture2D*>>>
  ::remove(&local_50,this_00,lVar3);
  pvVar2 = local_50;
  local_50 = (void *)0x0;
  if (pvVar2 != (void *)0x0) {
    if ((local_40 != '\0') && ((*(byte *)((long)pvVar2 + 0x10) & 1) != 0)) {
      lift_delete(*(void **)((long)pvVar2 + 0x20));
    }
    lift_delete(pvVar2);
  }
LAB_0088989c:
  if (((ulong)(*((void **)((char *)frame_70 + 0x0))) & 1) != 0) {
    lift_delete((*((undefined1 **)((char *)frame_70 + 0x10))));
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureCache_removeTextureForKey(0x7897a4UL, (void *)static_cast<void (*)(TextureCache *, void *)>(&cocos2d_TextureCache_removeTextureForKey));
