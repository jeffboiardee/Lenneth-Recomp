#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x4a9434

/* OnceDrawNode_create(LiteDraw*) */

DrawNode * OnceDrawNode_create(LiteDraw *param_1)

{
  undefined *puVar1;
  DrawNode *self;
  ulong uVar2;
  
  self = (DrawNode *)(lift_new(0x440));
                    /* try { // try from 004a9450 to 004a9457 has its CatchHandler @ 004a9494 */
  cocos2d_DrawNode_DrawNode(self,2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc3910, 0, 8);
  *(LiteDraw **)(((unsigned char *)self) + 0x430) = param_1;
  *(undefined4 *)(((unsigned char *)self) + 0x438) = 0;
  *(undefined **)self = puVar1 + 0x10;
  uVar2 = (decltype(uVar2))cocos2d_DrawNode_init(self);
  if ((uVar2 & 1) != 0) {
    cocos2d_Ref_autorelease((Ref *)self);
  }
  return self;
}


static lift_fn_register lift_reg_OnceDrawNode_create(0x3a9434UL, (void *)static_cast<DrawNode * (*)(LiteDraw *)>(&OnceDrawNode_create));
