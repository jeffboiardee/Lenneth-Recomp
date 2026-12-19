#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xpSetPrimPolyBoxGT4FP @ 0x4eb1a8

/* xpSetPrimPolyBoxGT4FP(unsigned long*, unsigned char*&, unsigned int, unsigned int, unsigned int,
   unsigned int, unsigned int, unsigned int, float, float, float, float, float, float, float, float,
   int, int) */

ulong * xpSetPrimPolyBoxGT4FP
                  (ulong *param_1,uchar **param_2,uint param_3,uint param_4,uint param_5,
                  uint param_6,uint param_7,uint param_8,float param_9,float param_10,float param_11
                  ,float param_12,float param_13,float param_14,float param_15,float param_16,
                  int param_17,int param_18)

{
  ulong *puVar1;
  ulong uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  fVar3 = param_9;
  if (param_17 == 1) {
    fVar4 = param_10 + param_12;
    fVar5 = param_9 + param_11;
  }
  else {
    fVar5 = param_9;
    if (param_17 == 2) {
      fVar3 = param_9 + param_11;
    }
    else {
      if (param_17 != 3) {
        fVar4 = param_10 + param_12;
        fVar3 = param_9 + param_11;
        goto LAB_004eb208;
      }
      fVar5 = param_9 + param_11;
    }
    fVar4 = param_10;
    param_10 = param_10 + param_12;
  }
LAB_004eb208:
  puVar1 = (ulong *)*param_2;
  *puVar1 = *param_1 & 0xfffffffffffffffc | *puVar1 & 3;
  *param_1 = (ulong)*param_2 & 0xfffffffffffffffc | *param_1 & 3;
  *param_2 = *param_2 + 0x78;
  uVar2 = *puVar1;
  *(uint *)(puVar1 + 1) = param_5;
  *(uint *)((long)puVar1 + 0x24) = param_6;
  *(uint *)(puVar1 + 7) = param_7;
  *(uint *)((long)puVar1 + 0x4c) = param_8;
  ((uchar *)((long)puVar1 + 0xc))[0] = '\0';
  ((uchar *)((long)puVar1 + 0xc))[1] = '\0';
  *(undefined4 *)(puVar1 + 0xc) = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  *(byte *)((long)puVar1 + 0xb) = (byte)(param_5 >> 0x18) & 3 | 0x7c;
  *(short *)((long)puVar1 + 0xe) = (short)param_4;
  *(uint *)(puVar1 + 2) = param_3;
  *(float *)((long)puVar1 + 0x14) = fVar5;
  *(float *)(puVar1 + 3) = param_10;
  *(float *)(puVar1 + 5) = fVar3;
  *(float *)((long)puVar1 + 0x2c) = param_10;
  *(float *)((long)puVar1 + 0x3c) = fVar5;
  *(float *)(puVar1 + 8) = fVar4;
  *(float *)(puVar1 + 10) = fVar3;
  *(float *)((long)puVar1 + 0x54) = fVar4;
  *(float *)((long)puVar1 + 0x1c) = param_13;
  *(float *)(puVar1 + 4) = param_14;
  *(float *)(puVar1 + 6) = param_13 + param_15;
  *(float *)((long)puVar1 + 0x34) = param_14;
  *(float *)((long)puVar1 + 0x44) = param_13;
  *(float *)(puVar1 + 9) = param_14 + param_16;
  *(float *)(puVar1 + 0xb) = param_13 + param_15;
  *(float *)((long)puVar1 + 0x5c) = param_14 + param_16;
  *puVar1 = uVar2 | 3;
  *(uchar *)((long)puVar1 + 0x27) = (uchar)param_18;
  return puVar1;
}


static lift_fn_register lift_reg_xpSetPrimPolyBoxGT4FP(0x3eb1a8UL, (void *)static_cast<ulong * (*)(ulong *, uchar **, uint, uint, uint, uint, uint, uint, float, float, float, float, float, float, float, float, int, int)>(&xpSetPrimPolyBoxGT4FP));
