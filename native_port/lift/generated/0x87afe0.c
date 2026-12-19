#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x87afe0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* lift_c_cocos2d_RenderState_StateBlock_create() */

Ref * cocos2d_RenderState_StateBlock_create(void) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_create");
/* lift_c_cocos2d_RenderState_StateBlock_create() */

Ref * cocos2d_RenderState_StateBlock_create(void)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  Ref *self;
  
  self = (Ref *)(lift_new(0x58));
  if (self != (Ref *)0x0) {
                    /* try { // try from 0087b004 to 0087b00b has its CatchHandler @ 0087b080 */
    cocos2d_Ref_Ref(self);
    *(undefined2 *)(((unsigned char *)self) + 0xc) = 0x100;
    *(undefined4 *)(((unsigned char *)self) + 0x10) = 0x201;
    *(undefined8 *)(((unsigned char *)self) + 0x40) = 0x1e0000001e00;
    uVar2 = (decltype(uVar2))lift_load(&_UNK_00a465a8, 0, 8);
    uVar1 = (decltype(uVar1))lift_load(&_DAT_00a465a0, 0, 8);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x14) = 0x1;
    *(undefined8 *)(((unsigned char *)self) + 0x20) = uVar2;
    *(undefined8 *)(((unsigned char *)self) + 0x18) = uVar1;
    uVar2 = (decltype(uVar2))lift_load(&_UNK_00a465b8, 0, 8);
    uVar1 = (decltype(uVar1))lift_load(&_DAT_00a465b0, 0, 8);
    *(undefined4 *)(((unsigned char *)self) + 0x3c) = 0x1e00;
    puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc4f98, 0, 8);
    *(unsigned char *)((char *)((unsigned char *)self) + 0xe) = 0x0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x0;
    *(undefined **)self = puVar3 + 0x10;
    *(undefined8 *)(((unsigned char *)self) + 0x34) = uVar2;
    *(undefined8 *)(((unsigned char *)self) + 0x2c) = uVar1;
    *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
    cocos2d_Ref_autorelease(self);
  }
  return self;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_create_77afe0(0x77afe0UL, (void *)static_cast<Ref * (*)()>(&cocos2d_RenderState_StateBlock_create));
