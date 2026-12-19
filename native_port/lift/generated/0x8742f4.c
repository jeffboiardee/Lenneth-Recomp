#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformInt @ 0x8742f4

/* cocos2d_GLProgramState_setUniformInt(lift_string const&, int) */

void __thiscall
cocos2d_GLProgramState_setUniformInt(GLProgramState *self,void *param_1,int param_2)

{
  long lVar1;
  long lVar2;
  piecewise_construct_t *local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  updateUniformsAndAttributes(self);
  lVar2 = std::
          __hash_table<std::__hash_value_type<lift_string,int>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,int>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,int>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,int>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x10),param_1);
  if (lVar2 != 0) {
    local_40 = (piecewise_construct_t *)(lVar2 + 0x28);
    lVar2 = std::
            __hash_table<std::__hash_value_type<int,cocos2d::UniformValue>,std::__unordered_map_hasher<int,std::__hash_value_type<int,cocos2d::UniformValue>,std::hash<int>,true>,std::__unordered_map_equal<int,std::__hash_value_type<int,cocos2d::UniformValue>,std::equal_to<int>,true>,std::allocator<std::__hash_value_type<int,cocos2d::UniformValue>>>
            ::
            __emplace_unique_key_args<int,std::piecewise_construct_t_const&,std::tuple<int_const&>,std::tuple<>>
                      ((int *)(((unsigned char *)self) + 0x38),local_40,(void *)&DAT_00a464ef,(void *)&local_40);
    *(int *)(lVar2 + 0x30) = param_2;
    *(undefined4 *)(lVar2 + 0x28) = 0;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_setUniformInt(0x7742f4UL, (void *)static_cast<void (*)(GLProgramState *, void *, int)>(&cocos2d_GLProgramState_setUniformInt));
