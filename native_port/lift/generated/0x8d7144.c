#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x8d7144

/* cocos2d_PrimitiveCommand_execute() const */

void __thiscall cocos2d_PrimitiveCommand_execute__0x8d7144(PrimitiveCommand *self)

{
  long *plVar1;
  long lVar2;
  long lVar3;
  
  cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0x1c));
  cocos2d_GL_blendFunc(*(uint *)(((unsigned char *)self) + 0x28),*(uint *)(((unsigned char *)self) + 0x2c));
  cocos2d_GLProgramState_apply(*(GLProgramState **)(((unsigned char *)self) + 0x20),(Mat4 *)(((unsigned char *)self) + 0x38));
  cocos2d_Primitive_draw(*(Primitive **)(((unsigned char *)self) + 0x30));
  lVar2 = (decltype(lVar2))cocos2d_Director_getInstance();
  lVar3 = *(long *)(lVar2 + 0x198);
  plVar1 = (long *)((long)&__DT_SYMTAB[0x5b29].st_name + lVar3);
  lVar2 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar3);
  *plVar1 = *plVar1 + 1;
  *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar3) =
       lVar2 + *(int *)(*(long *)(((unsigned char *)self) + 0x30) + 0x24);
  return;
}


static lift_fn_register lift_reg_cocos2d_PrimitiveCommand_execute(0x7d7144UL, (void *)static_cast<void (*)(PrimitiveCommand *)>(&cocos2d_PrimitiveCommand_execute__0x8d7144));
