#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x405950

/* ss_Player_create(ResourceManager*) */

Sprite * ss_Player_create(ResourceManager *param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  Sprite *self;
  ulong uVar3;
  Ref *this_00;
  
  self = (Sprite *)(lift_new(0x18a0));
                    /* try { // try from 00405970 to 00405973 has its CatchHandler @ 00405b98 */
  cocos2d_Sprite_Sprite(self);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009c93c0, 0, 8);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bbfcd8) + 0x648;
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bbfcd8) + 0x10;
  *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar1;
  *(undefined4 *)(((unsigned char *)self) + 0x4d4) = 0xffffffff;
  *(undefined8 *)(((unsigned char *)self) + 0x4e0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x4d8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x4f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x4e8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x500) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x4f8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x510) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x508) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x520) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x518) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x530) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x528) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x540) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x544) = uVar2;
  *(undefined2 *)(((unsigned char *)self) + 0x554) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x54c) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x558) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x55c) = 0xffffffff;
  *(undefined4 *)(((unsigned char *)self) + 0x1760) = 0xff;
  *(undefined8 *)(((unsigned char *)self) + 0x1764) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x176c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1774) = 0xff000000ff;
  *(undefined4 *)(((unsigned char *)self) + 0x177c) = 0xff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1780) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x17a0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1798) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17a8) = 0x3f0000003f000000;
  *(undefined8 *)(((unsigned char *)self) + 0x17b8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17b0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17c0) = 0xffffffffffffffff;
  *(undefined4 *)(((unsigned char *)self) + 0x17c8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1860) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1890) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x568) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x560) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x578) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x570) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x588) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x580) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x598) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x590) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5a8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5a0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5b8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5b0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5c8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5c0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5d8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5d0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5e8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5e0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5f8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x5f0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x608) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x600) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x618) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x610) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x628) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x620) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x638) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x630) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x648) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x640) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x658) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x650) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x668) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x660) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x678) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x670) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x688) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x680) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x698) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x690) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6a8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6a0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6b8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6b0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6c8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6c0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6d8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6d0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6e8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6e0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6f8) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x6f0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x708) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x700) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x718) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x710) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x728) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x720) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x738) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x730) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x748) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x740) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x758) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0x750) = 0x101010101010101;
  memset(((unsigned char *)self) + 0x760,0xff,0x1000);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009c93c8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x1784) = lift_load(&DAT_009c73a8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x178c) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x1790) = uVar2;
  uVar3 = (decltype(uVar3))cocos2d_Sprite_init(self);
  if ((uVar3 & 1) == 0) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
    self = (Sprite *)0x0;
  }
  else {
    ss_Player_setResourceManager((Player *)self,param_1);
    if ((Ref *)lift_load(&DAT_00c23548, 0, 8) == (Ref *)0x0) {
      this_00 = (Ref *)(lift_new(0x30));
                    /* try { // try from 00405b0c to 00405b0f has its CatchHandler @ 00405b8c */
      cocos2d_Ref_Ref(this_00);
      puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
      *(undefined8 *)(((unsigned char *)this_00) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
      *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
      *(undefined4 *)(((unsigned char *)this_00) + 0x28) = 0;
      *(undefined **)this_00 = puVar1 + 0x10;
      *(undefined2 *)(((unsigned char *)this_00) + 0x2c) = 1;
      cocos2d_Ref_autorelease(this_00);
      *(uint64_t *)&DAT_00c23548 = (uint64_t)this_00;
      cocos2d_Ref_retain(this_00);
    }
    *(Ref **)(((unsigned char *)self) + 0x538) = (Ref *)lift_load(&DAT_00c23548, 0, 8);
    cocos2d_Ref_autorelease((Ref *)self);
    cocos2d_Node_scheduleUpdate((Node *)self);
  }
  return self;
}


static lift_fn_register lift_reg_ss_Player_create(0x305950UL, (void *)static_cast<Sprite * (*)(ResourceManager *)>(&ss_Player_create));
