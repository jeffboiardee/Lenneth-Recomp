#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addGLProgram @ 0x871020

/* cocos2d_GLProgramCache_addGLProgram(cocos2d::GLProgram*, lift_string const&) */

void __thiscall
cocos2d_GLProgramCache_addGLProgram(GLProgramCache *self,GLProgram *param_1,void *param_2)

{
  void
  *this_00;
  long lVar1;
  void *pbVar2;
  long lVar3;
  Ref *this_01;
  void *local_60 [2];
  char local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  this_00 = (void
             *)(((unsigned char *)self) + 0x10);
  lVar3 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::GLProgram*>>>
          ::
          find<lift_string>
                    (this_00,param_2);
  if (lVar3 == 0) {
    this_01 = (Ref *)0x0;
    if (param_1 == (GLProgram *)0x0) goto LAB_00871104;
  }
  else {
    this_01 = (Ref *)(*(Ref **)(lVar3 + 0x28));
    if (this_01 == (Ref *)param_1) goto LAB_00871104;
  }
  lVar3 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::GLProgram*>>>
          ::
          find<lift_string>
                    (this_00,param_2);
  if (lVar3 != 0) {
    std::
    __hash_table<std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::GLProgram*>>>
    ::remove(local_60,this_00,lVar3);
    pbVar2 = (void *)(local_60[0]);
    local_60[0] = (void *)0x0;
    if (pbVar2 != (void *)0x0) {
      if ((local_50 != '\0') && (((byte)pbVar2[0x10] & 1) != 0)) {
        lift_delete(*(void **)((char *)pbVar2 + 0x20));
      }
      lift_delete(pbVar2);
    }
  }
  if (this_01 != (Ref *)0x0) {
    cocos2d_Ref_release(this_01);
  }
  if (param_1 != (GLProgram *)0x0) {
    cocos2d_Ref_retain((Ref *)param_1);
  }
  local_60[0] = param_2;
  lVar3 = std::
          __hash_table<std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::GLProgram*>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::GLProgram*>>>
          ::
          __emplace_unique_key_args<lift_string,std::piecewise_construct_t_const&,std::tuple<const lift_string&>,std::tuple<>>
                    ((void *)this_00,(piecewise_construct_t *)param_2,(void *)&DAT_00a463fe
                     ,(void *)local_60);
  *(GLProgram **)(lVar3 + 0x28) = param_1;
LAB_00871104:
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramCache_addGLProgram(0x771020UL, (void *)static_cast<void (*)(GLProgramCache *, GLProgram *, void *)>(&cocos2d_GLProgramCache_addGLProgram));
