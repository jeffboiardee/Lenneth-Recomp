#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x8ee410

/* cocos2d_Primitive_draw() */

void __thiscall cocos2d_Primitive_draw__0x8ee410(Primitive *self)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  if (*(VertexData **)(((unsigned char *)self) + 0x10) == (VertexData *)0x0) {
    return;
  }
  cocos2d_VertexData_use(*(VertexData **)(((unsigned char *)self) + 0x10));
  if (*(IndexBuffer **)(((unsigned char *)self) + 0x18) == (IndexBuffer *)0x0) {
    glDrawArrays(*(undefined4 *)(((unsigned char *)self) + 0x28),*(undefined4 *)(((unsigned char *)self) + 0x20),
                 *(undefined4 *)(((unsigned char *)self) + 0x24));
  }
  else {
    iVar1 = cocos2d_IndexBuffer_getType(*(IndexBuffer **)(((unsigned char *)self) + 0x18));
    uVar4 = 0x1403;
    if (iVar1 != 0) {
      uVar4 = 0x1405;
    }
    uVar2 = (decltype(uVar2))cocos2d_IndexBuffer_getVBO(*(IndexBuffer **)(((unsigned char *)self) + 0x18));
    glBindBuffer(0x8893,uVar2);
    iVar1 = *(int *)(((unsigned char *)self) + 0x20);
    iVar3 = cocos2d_IndexBuffer_getSizePerIndex(*(IndexBuffer **)(((unsigned char *)self) + 0x18));
    glDrawElements(*(undefined4 *)(((unsigned char *)self) + 0x28),*(undefined4 *)(((unsigned char *)self) + 0x24),uVar4,
                   (long)iVar3 * (long)iVar1);
  }
  glBindBuffer(0x8893,0);
  glBindBuffer(0x8892,0);
  return;
}


static lift_fn_register lift_reg_cocos2d_Primitive_draw(0x7ee410UL, (void *)static_cast<void (*)(Primitive *)>(&cocos2d_Primitive_draw__0x8ee410));
