#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// visit @ 0x4cbca0

/* FrameWallNode_visit(cocos2d::Renderer*, cocos2d::Mat4 const&, unsigned int) */

/* NOTE: hand-fixed: `b Node::visit` with x0..x3 passed through (this, renderer, transform, flags). */
void FrameWallNode_visit(FrameWallNode *self,Renderer *param_1,Mat4 *param_2,uint param_3)

{
  lift_icall((void *)&PTR_visit_00bbb768, self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_FrameWallNode_visit(0x3cbca0UL, (void *)static_cast<void (*)(FrameWallNode *, Renderer *, Mat4 *, uint)>(&FrameWallNode_visit));
