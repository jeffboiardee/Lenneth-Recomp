#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Director @ 0x83b6a0

/* cocos2d_Director_Director() */

void __thiscall cocos2d_Director_Director(Director *self)

{
  cocos2d_Ref_Ref((Ref *)self);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc3a08) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x10c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x134) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x130) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x150) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x178) = 0x0;
                    /* try { // try from 0083b744 to 0083b747 has its CatchHandler @ 0083b778 */
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x180));
  *(undefined4 *)(((unsigned char *)self) + 0x188) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x198) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 400) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1a8) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x1b0) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_Director(0x73b6a0UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_Director));
