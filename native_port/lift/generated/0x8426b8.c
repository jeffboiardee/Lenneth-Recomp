#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDirty @ 0x8426b8

/* cocos2d_EventDispatcher_setDirty(lift_string const&,
   cocos2d::EventDispatcher::DirtyFlag) */

void __thiscall
cocos2d_EventDispatcher_setDirty__0x8426b8(EventDispatcher *self,void *param_1,uint param_3)

{
  long lVar1;
  long lVar2;
    alignas(8) unsigned char frame_58[0x18];
  uint local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lVar2 = std::
          __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x38),param_1);
  if (lVar2 == 0) {
    lift_string_basic_string(((lift_string *)frame_58),param_1);
                    /* try { // try from 00842710 to 0084271f has its CatchHandler @ 00842758 */
    local_40 = param_3;
    std::
    __hash_table<std::__hash_value_type<lift_string,DirtyFlag>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,DirtyFlag>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,DirtyFlag>>>
    ::
    __emplace_unique_key_args<lift_string,std::pair<lift_string,DirtyFlag>>
              ((void
                *)(((unsigned char *)self) + 0x38),(void *)((lift_string *)frame_58),(pair_conflict *)((lift_string *)frame_58));
    if (((byte)((unsigned char *)frame_58)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_58 + 0x10))));
    }
  }
  else {
    *(uint *)(lVar2 + 0x28) = *(uint *)(lVar2 + 0x28) | param_3;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_setDirty(0x7426b8UL, (void *)static_cast<void (*)(EventDispatcher *, void *, uint)>(&cocos2d_EventDispatcher_setDirty__0x8426b8));
