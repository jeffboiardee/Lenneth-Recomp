#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x869fe4

/* cocos2d_BatchCommand_execute() */

void __thiscall cocos2d_BatchCommand_execute__0x869fe4(BatchCommand *self)

{
  cocos2d_GLProgram_use(*(GLProgram **)(((unsigned char *)self) + 0x20));
  cocos2d_GLProgram_setUniformsForBuiltins(*(GLProgram **)(((unsigned char *)self) + 0x20),(Mat4 *)(((unsigned char *)self) + 0x38));
  cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0x1c));
  cocos2d_GL_blendFunc(*(uint *)(((unsigned char *)self) + 0x28),*(uint *)(((unsigned char *)self) + 0x2c));
  cocos2d_TextureAtlas_drawQuads(*(TextureAtlas **)(((unsigned char *)self) + 0x30));
  return;
}


static lift_fn_register lift_reg_cocos2d_BatchCommand_execute(0x769fe4UL, (void *)static_cast<void (*)(BatchCommand *)>(&cocos2d_BatchCommand_execute__0x869fe4));
