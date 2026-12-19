#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateUniformsAndAttributes @ 0x873bf4

/* cocos2d_GLProgramState_updateUniformsAndAttributes() */

void __thiscall cocos2d_GLProgramState_updateUniformsAndAttributes(GLProgramState *self)

{
  long lVar1;
  undefined8 uVar2;
  long lVar3;
  uint *puVar4;
  long *plVar5;
  piecewise_construct_t *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  if (((unsigned char *)self)[0xc] != (unsigned char)0x0) {
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x20));
    if (plVar5 != (long *)0x0) {
      do {
        uVar2 = (decltype(uVar2))cocos2d_GLProgram_getUniform(*(GLProgram **)(((unsigned char *)self) + 0xb8),(void *)(plVar5 + 2));
        local_50 = (piecewise_construct_t *)(plVar5 + 5);
        lVar3 = std::
                __hash_table<std::__hash_value_type<int,cocos2d::UniformValue>,std::__unordered_map_hasher<int,std::__hash_value_type<int,cocos2d::UniformValue>,std::hash<int>,true>,std::__unordered_map_equal<int,std::__hash_value_type<int,cocos2d::UniformValue>,std::equal_to<int>,true>,std::allocator<std::__hash_value_type<int,cocos2d::UniformValue>>>
                ::
                __emplace_unique_key_args<int,std::piecewise_construct_t_const&,std::tuple<int_const&>,std::tuple<>>
                          ((int *)(((unsigned char *)self) + 0x38),local_50,(void *)&DAT_00a464ef,(void *)&local_50);
        *(undefined8 *)(lVar3 + 0x18) = uVar2;
        plVar5 = (long *)*plVar5;
      } while (plVar5 != (long *)0x0);
    }
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x70));
    *(undefined4 *)(((unsigned char *)self) + 0xb4) = 0;
    for (; plVar5 != (long *)0x0; plVar5 = (long *)*plVar5) {
      puVar4 = (uint *)cocos2d_GLProgram_getVertexAttrib(*(GLProgram **)(((unsigned char *)self) + 0xb8),(void *)(plVar5 + 2));
      plVar5[5] = (long)puVar4;
      if (*(char *)((long)plVar5 + 0x31) != '\0') {
        *(uint *)(((unsigned char *)self) + 0xb4) = *(uint *)(((unsigned char *)self) + 0xb4) | 1 << (ulong)(*puVar4 & 0x1f);
      }
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0xc) = 0x0;
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_updateUniformsAndAttributes(0x773bf4UL, (void *)static_cast<void (*)(GLProgramState *)>(&cocos2d_GLProgramState_updateUniformsAndAttributes));
