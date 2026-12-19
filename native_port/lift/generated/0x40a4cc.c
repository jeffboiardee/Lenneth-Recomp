#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CustomSprite @ 0x40a4cc

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_CustomSprite_CustomSprite() */

void __thiscall ss_CustomSprite_CustomSprite(CustomSprite *self)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  
  cocos2d_Sprite_Sprite((Sprite *)self);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc1850) + 0x10;
  puVar2 = (*(unsigned char **)&PTR_vtable_00bc1850) + 0x638;
  *(undefined8 *)(((unsigned char *)self) + 0x4d8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e0) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x4f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x4f8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x4e4) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x4e8) = 0;
  *(undefined **)self = puVar1;
  *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar2;
                    /* try { // try from 0040a52c to 0040a533 has its CatchHandler @ 0040a620 */
  cocos2d_Mat4_Mat4((Mat4 *)(((unsigned char *)self) + 0x500));
  uVar4 = (decltype(uVar4))lift_load(&_UNK_009c93a8, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&_DAT_009c93a0, 0, 8);
  uVar5 = (decltype(uVar5))NEON_fmov(0x3f800000,4);
  *(undefined8 *)(((unsigned char *)self) + 0x560) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x558) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x550) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x548) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x540) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x568) = uVar5;
  *(undefined4 *)(((unsigned char *)self) + 0x570) = 0xff;
  *(undefined8 *)(((unsigned char *)self) + 0x57c) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x574) = uVar3;
  *(undefined4 *)(((unsigned char *)self) + 0x58c) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x584) = 0x3f80000000000000;
  *(undefined8 *)(((unsigned char *)self) + 0x590) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x597) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5a8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5a0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5b8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5b0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5cd) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5e0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5d8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x5e8) = 0;
                    /* try { // try from 0040a5a4 to 0040a5a7 has its CatchHandler @ 0040a610 */
  SsPartState_SsPartState((SsPartState *)(((unsigned char *)self) + 0x5f8));
  *(undefined8 *)(((unsigned char *)self) + 0x710) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x708) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x700) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x6f8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x6f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x718) = uVar5;
  *(undefined4 *)(((unsigned char *)self) + 0x720) = 0xff;
  *(undefined8 *)(((unsigned char *)self) + 0x72c) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x724) = uVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x734) = 0x3f80000000000000;
  *(undefined4 *)(((unsigned char *)self) + 0x73c) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x740) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x747) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x788) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x758) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x750) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x768) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x760) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x778) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x770) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x77d) = 0;
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_CustomSprite(0x30a4ccUL, (void *)static_cast<void (*)(CustomSprite *)>(&ss_CustomSprite_CustomSprite));
