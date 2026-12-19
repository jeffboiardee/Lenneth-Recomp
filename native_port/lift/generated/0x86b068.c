#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// compileShader @ 0x86b068

/* cocos2d_GLProgram_compileShader(unsigned int*, unsigned int, char const*,
   lift_string
   const&) */

unsigned long __thiscall
cocos2d_GLProgram_compileShader(GLProgram *self,uint *param_1,uint param_2,char *param_3,void *param_4)

{
  long lVar1;
  bool bVar2;
  undefined8 uVar3;
  void *__ptr;
  int local_60;
  int local_5c;
  char *local_58;
  char *pcStack_50;
  void *local_48;
  char *pcStack_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (param_3 != (char *)0x0) {
    local_58 = (char *)"precision highp float;\n precision highp int;\n";
    if (param_2 != 0x8b31) {
      local_58 = (char *)"precision mediump float;\n precision mediump int;\n";
    }
    pcStack_50 = 
    "uniform mat4 CC_PMatrix;\nuniform mat4 CC_MVMatrix;\nuniform mat4 CC_MVPMatrix;\nuniform mat3 CC_NormalMatrix;\nuniform vec4 CC_Time;\nuniform vec4 CC_SinTime;\nuniform vec4 CC_CosTime;\nuniform vec4 CC_Random01;\nuniform sampler2D CC_Texture0;\nuniform sampler2D CC_Texture1;\nuniform sampler2D CC_Texture2;\nuniform sampler2D CC_Texture3;\n//CC INCLUDES END\n\n"
    ;
    local_48 = (void *)(*(void **)((char *)param_4 + 0x10));
    if (((byte)*(byte *)param_4 & 1) == 0) {
      local_48 = (void *)((char *)param_4 + 1);
    }
    pcStack_40 = (char *)(param_3);
    uVar3 = (decltype(uVar3))glCreateShader(param_2);
    *param_1 = (uint)uVar3;
    glShaderSource(uVar3,4,&local_58,0);
    glCompileShader(*param_1);
    glGetShaderiv(*param_1,0x8b81,&local_5c);
    if (local_5c != 0) {
      bVar2 = local_5c == 1;
      goto LAB_0086b158;
    }
    glGetShaderiv(*param_1,0x8b88,&local_60);
    __ptr = malloc((long)local_60);
    glGetShaderSource(*param_1,local_60,0,__ptr);
    free(__ptr);
  }
  bVar2 = false;
LAB_0086b158:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return bVar2;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_compileShader(0x76b068UL, (void *)static_cast<unsigned long (*)(GLProgram *, uint *, uint, char *, void *)>(&cocos2d_GLProgram_compileShader));
