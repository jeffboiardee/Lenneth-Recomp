#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// batchDraw @ 0x8d66c0

/* cocos2d_MeshCommand_batchDraw() */

void __thiscall cocos2d_MeshCommand_batchDraw__0x8d66c0(MeshCommand *self)

{
  long *plVar1;
  undefined8 *puVar2;
  long lVar3;
  long lVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  if (*(long *)(((unsigned char *)self) + 0x98) == 0) {
    cocos2d_GLProgramState_applyGLProgram(*(GLProgramState **)(((unsigned char *)self) + 0xa0),(Mat4 *)(((unsigned char *)self) + 0x58));
    cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0xb0));
    cocos2d_RenderState_StateBlock_bind(*(StateBlock **)(((unsigned char *)self) + 0xa8));
    glDrawElements(*(undefined4 *)(((unsigned char *)self) + 0x44),*(undefined4 *)(((unsigned char *)self) + 0x50),
                   *(undefined4 *)(((unsigned char *)self) + 0x48),0);
    lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
    lVar4 = *(long *)(lVar3 + 0x198);
    plVar1 = (long *)((long)&__DT_SYMTAB[0x5b29].st_name + lVar4);
    lVar3 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar4);
    *plVar1 = *plVar1 + 1;
    *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar4) = lVar3 + *(long *)(((unsigned char *)self) + 0x50);
  }
  else {
    lVar3 = *(long *)(*(long *)(((unsigned char *)self) + 0x98) + 0x78);
    puVar5 = (undefined8 *)(*(undefined8 **)(lVar3 + 0x60));
    puVar2 = (undefined8 *)(*(undefined8 **)(lVar3 + 0x68));
    if (puVar5 != puVar2) {
      do {
        cocos2d_Pass_bind((Pass *)*puVar5,(Mat4 *)(((unsigned char *)self) + 0x58));
        glDrawElements(*(undefined4 *)(((unsigned char *)self) + 0x44),*(undefined4 *)(((unsigned char *)self) + 0x50),
                       *(undefined4 *)(((unsigned char *)self) + 0x48),0);
        lVar3 = (decltype(lVar3))cocos2d_Director_getInstance();
        lVar4 = *(long *)(lVar3 + 0x198);
        plVar1 = (long *)((long)&__DT_SYMTAB[0x5b29].st_name + lVar4);
        lVar3 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar4);
        *plVar1 = *plVar1 + 1;
        *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar4) = lVar3 + *(long *)(((unsigned char *)self) + 0x50);
        puVar6 = (undefined8 *)(puVar5 + 1);
        cocos2d_Pass_unbind((Pass *)*puVar5);
        puVar5 = (undefined8 *)(puVar6);
      } while (puVar2 != puVar6);
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_MeshCommand_batchDraw(0x7d66c0UL, (void *)static_cast<void (*)(MeshCommand *)>(&cocos2d_MeshCommand_batchDraw__0x8d66c0));
