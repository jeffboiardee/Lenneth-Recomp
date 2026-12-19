#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x405174

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_CustomSprite_create() */

CustomSprite * ss_CustomSprite_create(void)

{
  undefined *puVar1;
  CustomSprite *self;
  ulong uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  self = (CustomSprite *)(lift_new(0x790));
                    /* try { // try from 0040518c to 0040518f has its CatchHandler @ 00405268 */
  ss_CustomSprite_CustomSprite(self);
  uVar2 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x4e8), self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
  if ((uVar2 & 1) == 0) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
    self = (CustomSprite *)0x0;
  }
  else {
    uVar7 = (decltype(uVar7))NEON_fmov(0x3f800000,4);
    *(undefined4 *)(((unsigned char *)self) + 0x570) = 0xff;
    uVar4 = *(undefined8 *)(puVar1 + 0x28);
    uVar3 = *(undefined8 *)(puVar1 + 0x20);
    uVar6 = *(undefined8 *)(puVar1 + 0x38);
    uVar5 = *(undefined8 *)(puVar1 + 0x30);
    *(undefined8 *)(((unsigned char *)self) + 0x568) = uVar7;
    *(undefined8 *)(((unsigned char *)self) + 0x538) = uVar6;
    *(undefined8 *)(((unsigned char *)self) + 0x530) = uVar5;
    uVar6 = *(undefined8 *)(puVar1 + 8);
    uVar5 = *(undefined8 *)puVar1;
    uVar8 = *(undefined8 *)(puVar1 + 0x18);
    uVar7 = *(undefined8 *)(puVar1 + 0x10);
    *(undefined8 *)(((unsigned char *)self) + 0x528) = uVar4;
    *(undefined8 *)(((unsigned char *)self) + 0x520) = uVar3;
    uVar4 = (decltype(uVar4))lift_load(&_UNK_009c93a8, 0, 8);
    uVar3 = (decltype(uVar3))lift_load(&_DAT_009c93a0, 0, 8);
    *(undefined8 *)(((unsigned char *)self) + 0x560) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x548) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x540) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x558) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x550) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x518) = uVar8;
    *(undefined8 *)(((unsigned char *)self) + 0x510) = uVar7;
    *(undefined8 *)(((unsigned char *)self) + 0x508) = uVar6;
    *(undefined8 *)(((unsigned char *)self) + 0x500) = uVar5;
    *(undefined8 *)(((unsigned char *)self) + 0x57c) = uVar4;
    *(undefined8 *)(((unsigned char *)self) + 0x574) = uVar3;
    *(undefined8 *)(((unsigned char *)self) + 0x584) = 0x3f80000000000000;
    *(undefined4 *)(((unsigned char *)self) + 0x58c) = 0x3f800000;
    *(undefined8 *)(((unsigned char *)self) + 0x590) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x597) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x5a8) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x5a0) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x5b8) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x5b0) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x5c8) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x5c0) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x5d0) = 0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
    uVar3 = (decltype(uVar3))cocos2d_Node_getGLProgram((Node *)self);
    *(undefined8 *)(((unsigned char *)self) + 0x4d8) = uVar3;
    cocos2d_Ref_autorelease((Ref *)self);
  }
  return self;
}


static lift_fn_register lift_reg_ss_CustomSprite_create(0x305174UL, (void *)static_cast<CustomSprite * (*)()>(&ss_CustomSprite_create));
