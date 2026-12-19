#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// GLProgram @ 0x86ab9c

/* cocos2d_GLProgram_GLProgram() */

void __thiscall cocos2d_GLProgram_GLProgram(GLProgram *self)

{
  undefined *puVar1;
  undefined8 uVar2;
  
  cocos2d_Ref_Ref((Ref *)self);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc1820) + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 0xc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
  *(undefined **)self = puVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x70) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x98) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xc0) = 0x3f800000;
  *(undefined4 *)(((unsigned char *)self) + 0xd0) = 0;
                    /* try { // try from 0086ac10 to 0086ac13 has its CatchHandler @ 0086ac40 */
  uVar2 = (decltype(uVar2))cocos2d_Director_getInstance();
  *(undefined8 *)(((unsigned char *)self) + 200) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x48) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_GLProgram(0x76ab9cUL, (void *)static_cast<void (*)(GLProgram *)>(&cocos2d_GLProgram_GLProgram));
