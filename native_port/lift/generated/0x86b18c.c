#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindPredefinedVertexAttribs @ 0x86b18c

/* cocos2d_GLProgram_bindPredefinedVertexAttribs() */

void __thiscall cocos2d_GLProgram_bindPredefinedVertexAttribs__0x86b18c(GLProgram *self)

{
  int iVar1;
  
  if (((DAT_00d89f10 & 1) == 0) && (iVar1 = __cxa_guard_acquire(&DAT_00d89f10), iVar1 != 0)) {
    DAT_00d89eb8 = 1;
    DAT_00d89ec8 = 2;
    DAT_00d89ed8 = 3;
    DAT_00d89ee8 = 4;
    *(uint64_t *)&DAT_00d89ea0 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_POSITION_00bc3398, 0, 8));
    DAT_00d89ef8 = 5;
    *(uint64_t *)&DAT_00d89eb0 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_COLOR_00bc3520, 0, 8));
    *(uint64_t *)&DAT_00d89ec0 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_TEX_COORD_00bc2b78, 0, 8));
    *(uint64_t *)&DAT_00d89ed0 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_TEX_COORD1_00bc26b0, 0, 8));
    *(uint64_t *)&DAT_00d89ee0 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_TEX_COORD2_00bc2930, 0, 8));
    *(uint64_t *)&DAT_00d89ef0 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_TEX_COORD3_00bc3938, 0, 8));
    *(uint64_t *)&DAT_00d89f00 = (uint64_t)(*(undefined8 *)lift_load(&PTR_ATTRIBUTE_NAME_NORMAL_00bc27e0, 0, 8));
    DAT_00d89ea8 = 0;
    DAT_00d89f08 = 6;
    __cxa_guard_release(&DAT_00d89f10);
  }
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89ea8),lift_load_arg(&DAT_00d89ea0));
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89eb8),lift_load_arg(&DAT_00d89eb0));
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89ec8),lift_load_arg(&DAT_00d89ec0));
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89ed8),lift_load_arg(&DAT_00d89ed0));
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89ee8),lift_load_arg(&DAT_00d89ee0));
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89ef8),lift_load_arg(&DAT_00d89ef0));
  glBindAttribLocation(*(undefined4 *)(((unsigned char *)self) + 0xc),lift_load_arg(&DAT_00d89f08),lift_load_arg(&DAT_00d89f00));
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_bindPredefinedVertexAttribs(0x76b18cUL, (void *)static_cast<void (*)(GLProgram *)>(&cocos2d_GLProgram_bindPredefinedVertexAttribs__0x86b18c));
