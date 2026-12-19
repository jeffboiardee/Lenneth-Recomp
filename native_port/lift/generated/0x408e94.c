#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeShaderProgram @ 0x408e94

/* ss_CustomSprite_changeShaderProgram(bool) */

void __thiscall ss_CustomSprite_changeShaderProgram(CustomSprite *self,bool param_1)

{
  bool bVar1;
  GLProgram *pGVar2;
  Ref *this_00;
  long lVar3;
  unsigned char CVar4;
  
  if ((unsigned char)param_1 != ((unsigned char *)self)[0x4e0]) {
    if (param_1) {
      pGVar2 = (GLProgram *)ss_CustomSprite_getCustomShaderProgram();
      bVar1 = pGVar2 == (GLProgram *)0x0;
      if (bVar1) {
        pGVar2 = (GLProgram *)(*(GLProgram **)(((unsigned char *)self) + 0x4d8));
        lVar3 = *(long *)(((unsigned char *)self) + 0x4f8);
      }
      else {
        lVar3 = *(long *)(((unsigned char *)self) + 0x4f8);
      }
      CVar4 = (unsigned char)!bVar1;
      if (lVar3 == 0) {
        this_00 = (Ref *)cocos2d_GLProgramState_create(pGVar2);
        *(Ref **)(((unsigned char *)self) + 0x4f8) = this_00;
        cocos2d_Ref_retain(this_00);
        lVar3 = *(long *)(((unsigned char *)self) + 0x4f8);
      }
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x300), self,lVar3);
    }
    else {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x2f8), self,*(undefined8 *)(((unsigned char *)self) + 0x4d8));
      CVar4 = (unsigned char)0x0;
    }
    ((unsigned char *)self)[0x4e0] = CVar4;
  }
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_changeShaderProgram(0x308e94UL, (void *)static_cast<void (*)(CustomSprite *, bool)>(&ss_CustomSprite_changeShaderProgram));
