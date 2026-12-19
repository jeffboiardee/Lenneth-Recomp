#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Texture2D @ 0x8821b8

/* cocos2d_Texture2D_Texture2D() */

void __thiscall cocos2d_Texture2D_Texture2D(Texture2D *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc0b58, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x14) = 0;
                    /* try { // try from 008821ec to 008821ef has its CatchHandler @ 0088221c */
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x24));
  *(undefined2 *)(((unsigned char *)self) + 0x2c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x38) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x48) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_Texture2D(0x7821b8UL, (void *)static_cast<void (*)(Texture2D *)>(&cocos2d_Texture2D_Texture2D));
