#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getUniform @ 0x86b7a4

/* cocos2d_GLProgram_getUniform(lift_string const&) */

long __thiscall cocos2d_GLProgram_getUniform(GLProgram *self,void *param_1)

{
  long lVar1;
  long lVar2;
  
  lVar2 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::Uniform>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::Uniform>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::Uniform>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::Uniform>>>
          ::
          find<lift_string>
                    ((void
                      *)(((unsigned char *)self) + 0x50),param_1);
  lVar1 = 0;
  if (lVar2 != 0) {
    lVar1 = lVar2 + 0x28;
  }
  return lVar1;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_getUniform(0x76b7a4UL, (void *)static_cast<long (*)(GLProgram *, void *)>(&cocos2d_GLProgram_getUniform));
