#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x411040

/* ss_SsPartState_init() */

void __thiscall ss_SsPartState_init(SsPartState *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0xa4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x3c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x34) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x44) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x6c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x7c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x74) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x8c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x84) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x9c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x94) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xac) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xbc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xcc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xf0) = 0x3f800000;
  return;
}


static lift_fn_register lift_reg_ss_SsPartState_init(0x311040UL, (void *)static_cast<void (*)(SsPartState *)>(&ss_SsPartState_init));
