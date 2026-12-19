#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// invalidateStateCache @ 0x88c1c8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* lift_c_cocos2d_GL_invalidateStateCache() */

void cocos2d_GL_invalidateStateCache(void) LIFT_C_LABEL("cocos2d_GL_invalidateStateCache");
/* lift_c_cocos2d_GL_invalidateStateCache() */

void cocos2d_GL_invalidateStateCache(void)

{
  cocos2d_Director_getInstance();
  cocos2d_Director_resetMatrixStack();
  *(uint32_t *)&DAT_00c1bc84 = (uint32_t)(0xffffffff);
  *(uint32_t *)&DAT_00c1bcc8 = (uint32_t)(0xffffffff);
  *(uint32_t *)&DAT_00c1bccc = (uint32_t)(0xffffffff);
  *(uint32_t *)&DAT_00d8a184 = (uint32_t)(0);
  *(uint64_t *)&_DAT_00c1bc90 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bc88 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bca0 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bc98 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bcb0 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bca8 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bcc0 = (uint64_t)(0xffffffffffffffff);
  *(uint64_t *)&_DAT_00c1bcb8 = (uint64_t)(0xffffffffffffffff);
  *(uint32_t *)&DAT_00d8a188 = (uint32_t)(0);
  return;
}

static lift_fn_register lift_reg_cocos2d_GL_invalidateStateCache_78c1c8(0x78c1c8UL, (void *)static_cast<void (*)()>(&cocos2d_GL_invalidateStateCache));
