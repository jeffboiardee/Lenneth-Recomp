#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// onDrawGLPoint @ 0x7ede74

/* cocos2d_DrawNode_onDrawGLPoint(cocos2d::Mat4 const&, unsigned int) */

void cocos2d_DrawNode_onDrawGLPoint(Mat4 *param_1,uint param_2)

{
  long *plVar1;
  long lVar2;
  GLProgramCache *self;
  GLProgram *this_00;
  ulong uVar3;
  long lVar4;
  long lVar5;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  self = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
  lift_string_lift_string
            (((lift_string *)frame_50),*(char **)lift_load(&PTR_SHADER_NAME_POSITION_COLOR_TEXASPOINTSIZE_00bc10b0, 0, 8));
                    /* try { // try from 007edeb8 to 007edec3 has its CatchHandler @ 007ee030 */
  this_00 = (GLProgram *)cocos2d_GLProgramCache_getGLProgram(self,(void *)((lift_string *)frame_50));
  if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_50 + 0x10))));
  }
  cocos2d_GLProgram_use(this_00);
  cocos2d_GLProgram_setUniformsForBuiltins(this_00,(Mat4 *)(ulong)param_2);
  cocos2d_GL_blendFunc(*(uint *)(((unsigned char *)param_1) + 800),*(uint *)(((unsigned char *)param_1) + 0x324));
  if (((unsigned char *)param_1)[0x421] != (unsigned char)0x0) {
    glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)param_1) + 0x2cc));
    glBufferData(0x8892,(long)*(int *)(((unsigned char *)param_1) + 0x2e8) * 0x14,*(undefined8 *)(((unsigned char *)param_1) + 0x2f0),
                 0x88e0);
    ((unsigned char *)param_1)[0x421] = (unsigned char)0x0;
  }
  cocos2d_Configuration_getInstance();
  uVar3 = (decltype(uVar3))cocos2d_Configuration_supportsShareableVAO();
  if ((uVar3 & 1) == 0) {
    glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)param_1) + 0x2cc));
    cocos2d_GL_enableVertexAttribs(7);
    glVertexAttribPointer(0,2,0x1406,0,0x14,0);
    glVertexAttribPointer(1,4,0x1401,1,0x14,8);
    glVertexAttribPointer(2,2,0x1406,0,0x14,0xc);
  }
  else {
    cocos2d_GL_bindVAO(*(uint *)(((unsigned char *)param_1) + 0x2c8));
  }
  glDrawArrays(0,0,*(undefined4 *)(((unsigned char *)param_1) + 0x2ec));
  cocos2d_Configuration_getInstance();
  uVar3 = (decltype(uVar3))cocos2d_Configuration_supportsShareableVAO();
  if ((uVar3 & 1) != 0) {
    cocos2d_GL_bindVAO(0);
  }
  glBindBuffer(0x8892,0);
  lVar4 = (decltype(lVar4))cocos2d_Director_getInstance();
  lVar5 = *(long *)(lVar4 + 0x198);
  plVar1 = (long *)((long)&__DT_SYMTAB[0x5b29].st_name + lVar5);
  lVar4 = *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar5);
  *plVar1 = *plVar1 + 1;
  *(long *)((long)&__DT_SYMTAB[0x5b29].st_value + lVar5) = lVar4 + *(int *)(((unsigned char *)param_1) + 0x2ec);
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_onDrawGLPoint(0x6ede74UL, (void *)static_cast<void (*)(Mat4 *, uint)>(&cocos2d_DrawNode_onDrawGLPoint));
