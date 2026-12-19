#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// WINDOW_DATA @ 0x4ae408

/* WindowManager_WINDOW_DATA_WINDOW_DATA() */

void __thiscall WindowManager_WINDOW_DATA_WINDOW_DATA(WINDOW_DATA *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0xffffffff000000ff;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 300) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x124) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x134) = 0xffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x0;
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_WINDOW_DATA(0x3ae408UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_WINDOW_DATA));
