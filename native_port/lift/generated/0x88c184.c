#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// useMaterial @ 0x88c184

/* cocos2d_TrianglesCommand_useMaterial() const */

void __thiscall cocos2d_TrianglesCommand_useMaterial__0x88c184(TrianglesCommand *self)

{
  cocos2d_GL_bindTexture2D(*(uint *)(((unsigned char *)self) + 0x1c));
  if (*(uint *)(((unsigned char *)self) + 0x90) != 0) {
    cocos2d_GL_bindTexture2DN(1,*(uint *)(((unsigned char *)self) + 0x90));
  }
  cocos2d_GL_blendFunc(*(uint *)(((unsigned char *)self) + 0x30),*(uint *)(((unsigned char *)self) + 0x34));
  cocos2d_GLProgramState_apply(*(GLProgramState **)(((unsigned char *)self) + 0x20),(Mat4 *)(((unsigned char *)self) + 0x50));
  return;
}


static lift_fn_register lift_reg_cocos2d_TrianglesCommand_useMaterial(0x78c184UL, (void *)static_cast<void (*)(TrianglesCommand *)>(&cocos2d_TrianglesCommand_useMaterial__0x88c184));
