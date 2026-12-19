#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawNumberOfQuads @ 0x8877ac

/* cocos2d_TextureAtlas_drawNumberOfQuads(long, long) */

void __thiscall
cocos2d_TextureAtlas_drawNumberOfQuads(TextureAtlas *self,long param_1,long param_2)

{
  long *plVar1;
  uint uVar2;
  Configuration *this_00;
  ulong uVar3;
  void *__dest;
  long lVar4;
  long lVar5;
  
  if (param_1 != 0) {
    uVar2 = (decltype(uVar2))cocos2d_Texture2D_getName(*(Texture2D **)(((unsigned char *)self) + 0x38));
    cocos2d_GL_bindTexture2D(uVar2);
    this_00 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar3 = (decltype(uVar3))cocos2d_Configuration_supportsShareableVAO();
    if (((uVar3 & 1) == 0) || (uVar3 = (decltype(uVar3))cocos2d_Configuration_supportsMapBuffer(this_00), (uVar3 & 1) == 0))
    {
      glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1c));
      if (((unsigned char *)self)[0x24] != (unsigned char)0x0) {
        glBufferSubData(0x8892,0,*(long *)(((unsigned char *)self) + 0x28) * 0x60,*(undefined8 *)(((unsigned char *)self) + 0x40));
        *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x0;
      }
      cocos2d_GL_enableVertexAttribs(7);
      glVertexAttribPointer(0,3,0x1406,0,0x18,0);
      glVertexAttribPointer(1,4,0x1401,1,0x18,0xc);
      glVertexAttribPointer(2,2,0x1406,0,0x18,0x10);
      glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x20));
      glDrawElements(4,(int)param_1 * 6,0x1403,param_2 * 0xc);
      glBindBuffer(0x8892,0);
    }
    else {
      if (((unsigned char *)self)[0x24] != (unsigned char)0x0) {
        glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0x1c));
        glBufferData(0x8892,*(long *)(((unsigned char *)self) + 0x30) * 0x60,0,0x88e8);
        __dest = (void *)glMapBufferOES(0x8892,0x88b9);
        memcpy(__dest,*(void **)(((unsigned char *)self) + 0x40),*(long *)(((unsigned char *)self) + 0x28) * 0x60);
        glUnmapBufferOES(0x8892);
        glBindBuffer(0x8892,0);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x0;
      }
      cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)self) + 0x18));
      glBindBuffer(0x8893,*(undefined4 *)(((unsigned char *)self) + 0x20));
      glDrawElements(4,(int)param_1 * 6,0x1403,param_2 * 0xc);
      cocos2d_GL_bindVAO(0);
    }
    glBindBuffer(0x8893,0);
    lVar4 = (decltype(lVar4))cocos2d_Director_getInstance();
    lVar5 = *(long *)(lVar4 + 0x198);
    plVar1 = (long *)((long)&__DT_SYMTAB[0x5b29].st_name + lVar5);
    lVar4 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar5);
    *plVar1 = *plVar1 + 1;
    *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar5) = lVar4 + param_1 * 6;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_drawNumberOfQuads(0x7877acUL, (void *)static_cast<void (*)(TextureAtlas *, long, long)>(&cocos2d_TextureAtlas_drawNumberOfQuads));
