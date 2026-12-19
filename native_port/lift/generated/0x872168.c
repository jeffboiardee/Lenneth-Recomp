#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040ea94(void);
// apply @ 0x872168

/* cocos2d_UniformValue_apply() */

void __thiscall cocos2d_UniformValue_apply(UniformValue *self)

{
  int iVar1;
  long lVar2;
  long *plVar3;
  int *piVar4;
  undefined8 local_38;
  undefined8 uStack_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  if (*(int *)(((unsigned char *)self) + 0x10) == 2) {
    local_38 = *(undefined8 *)self;
    uStack_30 = *(undefined8 *)(((unsigned char *)self) + 8);
    plVar3 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x18) + 0x20));
    if (plVar3 == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0040ea94();
    }
    lift_icall((void *)(*plVar3 + 0x30), plVar3,&uStack_30,&local_38);
  }
  else {
    piVar4 = (int *)(*(int **)self);
    iVar1 = piVar4[2];
    if (*(int *)(((unsigned char *)self) + 0x10) == 1) {
      if (iVar1 < 0x8b51) {
        if (iVar1 == 0x1406) {
          cocos2d_GLProgram_setUniformLocationWith1fv(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float **)(((unsigned char *)self) + 0x18),
                     *(uint *)(((unsigned char *)self) + 0x20));
        }
        else if (iVar1 == 0x8b50) {
          cocos2d_GLProgram_setUniformLocationWith2fv(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float **)(((unsigned char *)self) + 0x18),
                     *(uint *)(((unsigned char *)self) + 0x20));
        }
      }
      else if (iVar1 == 0x8b51) {
        cocos2d_GLProgram_setUniformLocationWith3fv(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float **)(((unsigned char *)self) + 0x18),*(uint *)(((unsigned char *)self) + 0x20)
                  );
      }
      else if (iVar1 == 0x8b52) {
        cocos2d_GLProgram_setUniformLocationWith4fv(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float **)(((unsigned char *)self) + 0x18),*(uint *)(((unsigned char *)self) + 0x20)
                  );
      }
    }
    else {
      switch(iVar1) {
      case 0x8b50:
        cocos2d_GLProgram_setUniformLocationWith2f(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float *)(((unsigned char *)self) + 0x18),*(float *)(((unsigned char *)self) + 0x1c)
                  );
        break;
      case 0x8b51:
        cocos2d_GLProgram_setUniformLocationWith3f(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float *)(((unsigned char *)self) + 0x18),*(float *)(((unsigned char *)self) + 0x1c)
                   ,*(float *)(((unsigned char *)self) + 0x20));
        break;
      case 0x8b52:
        cocos2d_GLProgram_setUniformLocationWith4f(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float *)(((unsigned char *)self) + 0x18),*(float *)(((unsigned char *)self) + 0x1c)
                   ,*(float *)(((unsigned char *)self) + 0x20),*(float *)(((unsigned char *)self) + 0x24));
        break;
      case 0x8b53:
      case 0x8b54:
      case 0x8b55:
      case 0x8b56:
      case 0x8b57:
      case 0x8b58:
      case 0x8b59:
      case 0x8b5a:
      case 0x8b5b:
      case 0x8b5d:
      case 0x8b5f:
        break;
      case 0x8b5c:
        cocos2d_GLProgram_setUniformLocationWithMatrix4fv(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,(float *)(((unsigned char *)self) + 0x18),1);
        break;
      case 0x8b5e:
        cocos2d_GLProgram_setUniformLocationWith1i(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(int *)(((unsigned char *)self) + 0x1c))
        ;
        cocos2d_GL_bindTexture2DN(*(uint *)(((unsigned char *)self) + 0x1c),*(uint *)(((unsigned char *)self) + 0x18));
        break;
      case 0x8b60:
        cocos2d_GLProgram_setUniformLocationWith1i(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(int *)(((unsigned char *)self) + 0x1c))
        ;
        cocos2d_GL_bindTextureN(*(uint *)(((unsigned char *)self) + 0x1c),*(uint *)(((unsigned char *)self) + 0x18),0x8513);
        break;
      default:
        if (iVar1 == 0x1404) {
          cocos2d_GLProgram_setUniformLocationWith1i(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(int *)(((unsigned char *)self) + 0x18));
        }
        else if (iVar1 == 0x1406) {
          cocos2d_GLProgram_setUniformLocationWith1f(*(GLProgram **)(((unsigned char *)self) + 8),*piVar4,*(float *)(((unsigned char *)self) + 0x18));
        }
      }
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_UniformValue_apply(0x772168UL, (void *)static_cast<void (*)(UniformValue *)>(&cocos2d_UniformValue_apply));
