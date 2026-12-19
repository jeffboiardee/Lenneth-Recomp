#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LoopScrollAttachment @ 0x4b5f4c

/* LoopScrollAttachment_LoopScrollAttachment(ScrollModule*, int, int, float, float) */

void __thiscall
LoopScrollAttachment_LoopScrollAttachment(LoopScrollAttachment *self,ScrollModule *param_1,int param_2,int param_3,float param_4,
          float param_5)

{
  int iVar1;
  
  *(float *)(((unsigned char *)self) + 0x20) = param_4;
  *(float *)(((unsigned char *)self) + 0x8c) = param_5;
  iVar1 = (param_3 + -1) * param_2;
  *(ScrollModule **)self = param_1;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x6c) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x3c) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x58) = 0;
  *(int *)(((unsigned char *)self) + 0x24) = param_2;
  *(int *)(((unsigned char *)self) + 0x28) = param_3;
  *(undefined4 *)(((unsigned char *)self) + 0x70) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x74) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(int *)(((unsigned char *)self) + 0x2c) = param_3 * param_2;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x34) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0xffffffffffffffff;
  *(undefined4 *)(((unsigned char *)self) + 0x80) = 0xffffffff;
  *(int *)(((unsigned char *)self) + 0x48) = iVar1;
  *(int *)(((unsigned char *)self) + 0x4c) = iVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x84) = 0;
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_LoopScrollAttachment(0x3b5f4cUL, (void *)static_cast<void (*)(LoopScrollAttachment *, ScrollModule *, int, int, float, float)>(&LoopScrollAttachment_LoopScrollAttachment));
