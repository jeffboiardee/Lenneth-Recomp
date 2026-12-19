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
  if ((*(int32_t *)&DAT_00c1bc88) == param_1) {
    *(uint32_t *)&DAT_00c1bc88 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bc8c) == param_1) {
    *(uint32_t *)&DAT_00c1bc8c = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bc90) == param_1) {
    *(uint32_t *)&DAT_00c1bc90 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bc94) == param_1) {
    *(uint32_t *)&DAT_00c1bc94 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bc98) == param_1) {
    *(uint32_t *)&DAT_00c1bc98 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bc9c) == param_1) {
    *(uint32_t *)&DAT_00c1bc9c = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bca0) == param_1) {
    *(uint32_t *)&DAT_00c1bca0 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bca4) == param_1) {
    *(uint32_t *)&DAT_00c1bca4 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bca8) == param_1) {
    *(uint32_t *)&DAT_00c1bca8 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcac) == param_1) {
    *(uint32_t *)&DAT_00c1bcac = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcb0) == param_1) {
    *(uint32_t *)&DAT_00c1bcb0 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcb4) == param_1) {
    *(uint32_t *)&DAT_00c1bcb4 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcb8) == param_1) {
    *(uint32_t *)&DAT_00c1bcb8 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcbc) == param_1) {
    *(uint32_t *)&DAT_00c1bcbc = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcc0) == param_1) {
    *(uint32_t *)&DAT_00c1bcc0 = (uint32_t)(0xffffffff);
  }
  if ((*(int32_t *)&DAT_00c1bcc4) == param_1) {
    *(uint32_t *)&DAT_00c1bcc4 = (uint32_t)(0xffffffff);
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
