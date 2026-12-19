#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// render @ 0x87e614

/* cocos2d_Renderer_render() */

void __thiscall cocos2d_Renderer_render__0x87e614(Renderer *self)

{
  undefined8 *puVar1;
  RenderQueue *pRVar2;
  long lVar3;
  ulong uVar4;
  long lVar5;
  long lVar6;
  RenderQueue *pRVar7;
  undefined1 *local_60;
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1b00b0) = 0x1;
  if (((byte *)self)[0x1b0098] != (byte)0x0) {
    pRVar7 = (RenderQueue *)(*(RenderQueue **)(((unsigned char *)self) + 0x40));
    pRVar2 = (RenderQueue *)(*(RenderQueue **)(((unsigned char *)self) + 0x48));
    if (pRVar7 != pRVar2) {
      do {
        local_60 = (undefined1 *)(lift_code_addr(LAB_0087cad0));
        std::
        __sort<bool(*&)(cocos2d::RenderCommand*,cocos2d::RenderCommand*),cocos2d::RenderCommand**>
                  (*(RenderCommand ***)(((unsigned char *)pRVar7) + 0x30),*(RenderCommand ***)(((unsigned char *)pRVar7) + 0x38),
                   (_func_bool_RenderCommand_ptr_RenderCommand_ptr *)&local_60);
        local_60 = (undefined1 *)(lift_code_addr(LAB_0087cae4));
        std::
        __sort<bool(*&)(cocos2d::RenderCommand*,cocos2d::RenderCommand*),cocos2d::RenderCommand**>
                  (*(RenderCommand ***)pRVar7,*(RenderCommand ***)(((unsigned char *)pRVar7) + 8),
                   (_func_bool_RenderCommand_ptr_RenderCommand_ptr *)&local_60);
        local_60 = (undefined1 *)(lift_code_addr(LAB_0087cae4));
        std::
        __sort<bool(*&)(cocos2d::RenderCommand*,cocos2d::RenderCommand*),cocos2d::RenderCommand**>
                  (*(RenderCommand ***)(((unsigned char *)pRVar7) + 0x60),*(RenderCommand ***)(((unsigned char *)pRVar7) + 0x68),
                   (_func_bool_RenderCommand_ptr_RenderCommand_ptr *)&local_60);
        pRVar7 = (RenderQueue *)(((unsigned char *)pRVar7) + 0x80);
      } while (pRVar2 != pRVar7);
      pRVar7 = (RenderQueue *)(*(RenderQueue **)(((unsigned char *)self) + 0x40));
    }
    cocos2d_Renderer_visitRenderQueue(self,pRVar7);
  }
  lVar6 = *(long *)(((unsigned char *)self) + 0x40);
  if (*(long *)(((unsigned char *)self) + 0x48) != lVar6) {
    uVar4 = 0;
    lVar5 = 0x68;
    do {
      puVar1 = (undefined8 *)(lVar6 + lVar5);
      puVar1[-0xc] = (undefined8)(puVar1[-0xd]);
      puVar1[-9] = (undefined8)(puVar1[-10]);
      puVar1[-6] = (undefined8)(puVar1[-7]);
      puVar1[-3] = (undefined8)(puVar1[-4]);
      *puVar1 = (undefined8)(puVar1[-1]);
      lVar6 = *(long *)(((unsigned char *)self) + 0x40);
      uVar4 = uVar4 + 1;
      lVar5 = lVar5 + 0x80;
    } while (uVar4 < (ulong)(*(long *)(((unsigned char *)self) + 0x48) - lVar6 >> 7));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x68) = *(undefined8 *)(((unsigned char *)self) + 0x60);
  *(undefined8 *)(((unsigned char *)self) + 0x1b0090) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1b00b0) = 0x0;
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_render(0x77e614UL, (void *)static_cast<void (*)(Renderer *)>(&cocos2d_Renderer_render__0x87e614));
