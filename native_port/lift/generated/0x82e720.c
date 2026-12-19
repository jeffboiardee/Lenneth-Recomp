#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Image @ 0x82e720

/* cocos2d_Image_Image() */

void __thiscall cocos2d_Image_Image(Image *self)

{
  undefined8 uVar1;
  undefined *puVar2;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc07a8, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&DAT_00a43b88, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x138) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x13c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined **)self = puVar2 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x2c) = uVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Image_Image(0x72e720UL, (void *)static_cast<void (*)(Image *)>(&cocos2d_Image_Image));
