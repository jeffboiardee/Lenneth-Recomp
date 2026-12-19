#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Player @ 0x40535c

/* ss_Player_Player() */

void __thiscall ss_Player_Player(Player *self)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  long lVar4;
  
  cocos2d_Sprite_Sprite((Sprite *)self);
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bbfcd8, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009c93c0, 0, 8);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bbfcd8) + 0x10;
  *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar3 + 0x648;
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
  *(undefined8 *)(((unsigned char *)self) + 0x54c) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x554) = 0;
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
  memset(((unsigned char *)self) + 0x760,0xff,0x800);
  lVar4 = 0;
  do {
    lVar1 = lVar4 + 0x20;
    *(undefined8 *)(((unsigned char *)self) + lVar4 + 0xf68) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)self) + lVar4 + 0xf60) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)self) + lVar4 + 0xf78) = 0xffffffffffffffff;
    *(undefined8 *)(((unsigned char *)self) + lVar4 + 0xf70) = 0xffffffffffffffff;
    uVar2 = (decltype(uVar2))lift_load(&DAT_009c93c8, 0, 8);
    lVar4 = lVar1;
  } while (lVar1 != 0x800);
  *(undefined8 *)(((unsigned char *)self) + 0x1784) = lift_load(&DAT_009c73a8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x178c) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x1790) = uVar2;
  return;
}


static lift_fn_register lift_reg_ss_Player_Player(0x30535cUL, (void *)static_cast<void (*)(Player *)>(&ss_Player_Player));
