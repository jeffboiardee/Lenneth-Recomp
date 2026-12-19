#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x8cb084

/* cocos2d_LabelAtlas_create() */

AtlasNode * cocos2d_LabelAtlas_create(void)

{
  undefined *puVar1;
  undefined *puVar2;
  AtlasNode *self;
  
  self = (AtlasNode *)(lift_new(0x3e0));
  if (self != (AtlasNode *)0x0) {
                    /* try { // try from 008cb0a8 to 008cb0af has its CatchHandler @ 008cb108 */
    cocos2d_AtlasNode_AtlasNode(self);
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4038) + 0x570;
    puVar2 = (*(unsigned char **)&PTR_vtable_00bc4038) + 0x5b0;
    *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4038) + 0x10;
    *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar1;
    *(undefined **)(((unsigned char *)self) + 0x3b8) = puVar2;
                    /* try { // try from 008cb0d4 to 008cb0df has its CatchHandler @ 008cb0f8 */
    lift_string_lift_string
              ((lift_string *)
               (((unsigned char *)self) + 0x3c0),"");
    cocos2d_Ref_autorelease((Ref *)self);
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_LabelAtlas_create(0x7cb084UL, (void *)static_cast<AtlasNode * (*)()>(&cocos2d_LabelAtlas_create));
