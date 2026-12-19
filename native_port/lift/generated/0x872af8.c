#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x872af8

/* cocos2d_GLProgramState_init(cocos2d::GLProgram*) */

undefined8 __thiscall cocos2d_GLProgramState_init__0x872af8(GLProgramState *self,GLProgram *param_1)

{
  long lVar1;
  long *plVar2;
  long lVar3;
  long *plVar4;
  long lVar5;
  ulong uVar6;
  code *pcVar7;
  long *plVar8;
  piecewise_construct_t *local_b8;
  piecewise_construct_t *local_b0;
  ulong uStack_a8;
  long *local_a0;
  long *plStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  *(GLProgram **)(((unsigned char *)self) + 0xb8) = param_1;
  cocos2d_Ref_retain((Ref *)param_1);
  uVar6 = *(ulong *)(((unsigned char *)self) + 0xb8);
  plVar8 = (long *)(*(long **)(uVar6 + 0x88));
  if (plVar8 != (long *)0x0) {
    do {
      local_b8 = (piecewise_construct_t *)(plVar8 + 2);
      local_b0 = (piecewise_construct_t *)(plVar8 + 5);
      uStack_a8 = uStack_a8 & 0xffffffffffff0000;
      local_a0 = (long *)0x0;
      plStack_98 = (long *)0x0;
      local_90 = 0;
                    /* try { // try from 00872b88 to 00872b9b has its CatchHandler @ 00872d08 */
      lVar3 = std::
              __hash_table<std::__hash_value_type<lift_string,cocos2d::VertexAttribValue>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,cocos2d::VertexAttribValue>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,cocos2d::VertexAttribValue>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,cocos2d::VertexAttribValue>>>
              ::
              __emplace_unique_key_args<lift_string,std::piecewise_construct_t_const&,std::tuple<const lift_string&>,std::tuple<>>
                        ((void *)(((unsigned char *)self) + 0x60),local_b8,(void *)&DAT_00a464ef,
                         (void *)&local_b8);
      plVar2 = (long *)(local_a0);
      *(undefined2 *)(lVar3 + 0x30) = (undefined2)uStack_a8;
      *(piecewise_construct_t **)(lVar3 + 0x28) = local_b0;
      *(undefined8 *)(lVar3 + 0x48) = local_90;
      *(long **)(lVar3 + 0x40) = plStack_98;
      *(long **)(lVar3 + 0x38) = local_a0;
      if (((char)uStack_a8 != '\0') && (local_a0 != (long *)0x0)) {
        plVar4 = (long *)local_a0[4];
        if (local_a0 == plVar4) {
          pcVar7 = (code *)(*(void **)(*plVar4 + 0x20));
LAB_00872b5c:
          lift_fcall((unsigned long)((unsigned long)pcVar7));
        }
        else if (plVar4 != (long *)0x0) {
          pcVar7 = (code *)(*(void **)(*plVar4 + 0x28));
          goto LAB_00872b5c;
        }
        lift_delete(plVar2);
      }
      plVar8 = (long *)*plVar8;
    } while (plVar8 != (long *)0x0);
    uVar6 = *(ulong *)(((unsigned char *)self) + 0xb8);
  }
  plVar8 = (long *)(*(long **)(uVar6 + 0x60));
  if (plVar8 == (long *)0x0) {
LAB_00872cd4:
    if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
      __stack_chk_fail();
    }
    return 1;
  }
  do {
    local_b8 = (piecewise_construct_t *)(plVar8 + 5);
    local_a0 = (long *)((ulong)local_a0 & 0xffffffff00000000);
    uStack_70 = 0;
    local_78 = 0;
    uStack_60 = 0;
    uStack_68 = 0;
    local_90 = 0;
    plStack_98 = (long *)0x0;
    uStack_80 = 0;
    uStack_88 = 0;
                    /* try { // try from 00872c28 to 00872c7b has its CatchHandler @ 00872d20 */
    local_b0 = (piecewise_construct_t *)(local_b8);
    uStack_a8 = uVar6;
    lVar3 = std::
            __hash_table<std::__hash_value_type<int,cocos2d::UniformValue>,std::__unordered_map_hasher<int,std::__hash_value_type<int,cocos2d::UniformValue>,std::hash<int>,true>,std::__unordered_map_equal<int,std::__hash_value_type<int,cocos2d::UniformValue>,std::equal_to<int>,true>,std::allocator<std::__hash_value_type<int,cocos2d::UniformValue>>>
            ::
            __emplace_unique_key_args<int,std::piecewise_construct_t_const&,std::tuple<int_const&>,std::tuple<>>
                      ((int *)(((unsigned char *)self) + 0x38),local_b8,(void *)&DAT_00a464ef,(void *)&local_b8);
    local_b8 = (piecewise_construct_t *)(plVar8 + 2);
    *(int *)(lVar3 + 0x28) = (int)local_a0;
    *(ulong *)(lVar3 + 0x20) = uStack_a8;
    *(piecewise_construct_t **)(lVar3 + 0x18) = local_b0;
    *(undefined8 *)(lVar3 + 0x58) = uStack_70;
    *(undefined8 *)(lVar3 + 0x50) = local_78;
    *(undefined8 *)(lVar3 + 0x68) = uStack_60;
    *(undefined8 *)(lVar3 + 0x60) = uStack_68;
    *(undefined8 *)(lVar3 + 0x38) = local_90;
    *(long **)(lVar3 + 0x30) = plStack_98;
    *(undefined8 *)(lVar3 + 0x48) = uStack_80;
    *(undefined8 *)(lVar3 + 0x40) = uStack_88;
    lVar3 = plVar8[5];
    lVar5 = std::
            __hash_table<std::__hash_value_type<lift_string,int>,std::__unordered_map_hasher<lift_string,std::__hash_value_type<lift_string,int>,std::hash<lift_string>,true>,std::__unordered_map_equal<lift_string,std::__hash_value_type<lift_string,int>,std::equal_to<lift_string>,true>,std::allocator<std::__hash_value_type<lift_string,int>>>
            ::
            __emplace_unique_key_args<lift_string,std::piecewise_construct_t_const&,std::tuple<const lift_string&>,std::tuple<>>
                      ((void *)(((unsigned char *)self) + 0x10),local_b8,(void *)&DAT_00a464ef,
                       (void *)&local_b8);
    plVar2 = (long *)(plStack_98);
    *(int *)(lVar5 + 0x28) = (int)lVar3;
    if (((int)local_a0 == 2) && (plStack_98 != (long *)0x0)) {
      plVar4 = (long *)plStack_98[4];
      if (plStack_98 == plVar4) {
        pcVar7 = (code *)(*(void **)(*plVar4 + 0x20));
LAB_00872cb8:
        lift_fcall((unsigned long)((unsigned long)pcVar7));
      }
      else if (plVar4 != (long *)0x0) {
        pcVar7 = (code *)(*(void **)(*plVar4 + 0x28));
        goto LAB_00872cb8;
      }
      lift_delete(plVar2);
    }
    plVar8 = (long *)*plVar8;
    if (plVar8 == (long *)0x0) goto LAB_00872cd4;
    uVar6 = *(ulong *)(((unsigned char *)self) + 0xb8);
  } while( true );
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_init(0x772af8UL, (void *)static_cast<undefined8 (*)(GLProgramState *, GLProgram *)>(&cocos2d_GLProgramState_init__0x872af8));
