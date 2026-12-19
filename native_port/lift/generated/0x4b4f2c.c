#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLoopScrollAttachment @ 0x4b4f2c

/* ScrollModule_createLoopScrollAttachment(int, int, float, float) */

void __thiscall
ScrollModule_createLoopScrollAttachment(ScrollModule *self,int param_1,int param_2,float param_3,float param_4)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)(lift_new(0x90));
  iVar1 = (param_2 + -1) * param_1;
  *puVar2 = (undefined8)(self);
  puVar2[1] = (undefined8)(0);
  puVar2[2] = (undefined8)(0);
  puVar2[3] = (undefined8)(0);
  *(undefined1 *)((long)puVar2 + 0x6c) = 0;
  *(undefined1 *)((long)puVar2 + 0x3c) = 0;
  *(float *)(puVar2 + 4) = param_3;
  *(undefined4 *)(puVar2 + 0xb) = 0;
  *(float *)((long)puVar2 + 0x8c) = param_4;
  *(int *)((long)puVar2 + 0x24) = param_1;
  *(int *)(puVar2 + 5) = param_2;
  *(undefined4 *)(puVar2 + 0xe) = 0;
  *(undefined1 *)((long)puVar2 + 0x74) = 0;
  *(undefined8 *)((long)puVar2 + 100) = 0;
  *(undefined8 *)((long)puVar2 + 0x5c) = 0;
  puVar2[10] = (undefined8)(0);
  puVar2[8] = (undefined8)(0);
  *(int *)((long)puVar2 + 0x2c) = param_2 * param_1;
  *(undefined4 *)(puVar2 + 6) = 0;
  *(undefined8 *)((long)puVar2 + 0x34) = 0;
  puVar2[0xf] = (undefined8)(0xffffffffffffffff);
  *(undefined4 *)(puVar2 + 0x10) = 0xffffffff;
  *(undefined8 *)((long)puVar2 + 0x84) = 0;
  *(int *)(puVar2 + 9) = iVar1;
  *(int *)((long)puVar2 + 0x4c) = iVar1;
  *(undefined8 **)(((unsigned char *)self) + 0xa0) = puVar2;
  return;
}


static lift_fn_register lift_reg_ScrollModule_createLoopScrollAttachment(0x3b4f2cUL, (void *)static_cast<void (*)(ScrollModule *, int, int, float, float)>(&ScrollModule_createLoopScrollAttachment));
