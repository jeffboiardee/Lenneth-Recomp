#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// deleteTexture @ 0x88c568

/* cocos2d_GL_deleteTexture(unsigned int) */

void cocos2d_GL_deleteTexture__0x88c568(uint param_1)

{
  long lVar1;
  uint local_2c;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  if (DAT_00c1bc88 == param_1) {
    DAT_00c1bc88 = 0xffffffff;
  }
  if (DAT_00c1bc8c == param_1) {
    DAT_00c1bc8c = 0xffffffff;
  }
  if (DAT_00c1bc90 == param_1) {
    DAT_00c1bc90 = 0xffffffff;
  }
  if (DAT_00c1bc94 == param_1) {
    DAT_00c1bc94 = 0xffffffff;
  }
  if (DAT_00c1bc98 == param_1) {
    DAT_00c1bc98 = 0xffffffff;
  }
  if (DAT_00c1bc9c == param_1) {
    DAT_00c1bc9c = 0xffffffff;
  }
  if (DAT_00c1bca0 == param_1) {
    DAT_00c1bca0 = 0xffffffff;
  }
  if (DAT_00c1bca4 == param_1) {
    DAT_00c1bca4 = 0xffffffff;
  }
  if (DAT_00c1bca8 == param_1) {
    DAT_00c1bca8 = 0xffffffff;
  }
  if (DAT_00c1bcac == param_1) {
    DAT_00c1bcac = 0xffffffff;
  }
  if (DAT_00c1bcb0 == param_1) {
    DAT_00c1bcb0 = 0xffffffff;
  }
  if (DAT_00c1bcb4 == param_1) {
    DAT_00c1bcb4 = 0xffffffff;
  }
  if (DAT_00c1bcb8 == param_1) {
    DAT_00c1bcb8 = 0xffffffff;
  }
  if (DAT_00c1bcbc == param_1) {
    DAT_00c1bcbc = 0xffffffff;
  }
  if (DAT_00c1bcc0 == param_1) {
    DAT_00c1bcc0 = 0xffffffff;
  }
  if (DAT_00c1bcc4 == param_1) {
    DAT_00c1bcc4 = 0xffffffff;
  }
  local_2c = param_1;
  glDeleteTextures(1,&local_2c);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_deleteTexture(0x78c568UL, (void *)static_cast<void (*)(uint)>(&cocos2d_GL_deleteTexture__0x88c568));
