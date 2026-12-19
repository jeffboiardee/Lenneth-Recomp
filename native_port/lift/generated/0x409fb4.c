#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setState @ 0x409fb4

/* ss_CustomSprite_setState(ss::State const&) */

void __thiscall ss_CustomSprite_setState(CustomSprite *self,State *param_1)

{
  if (*(int *)(((unsigned char *)self) + 0x540) != *(int *)param_1) {
    *(int *)(((unsigned char *)self) + 0x540) = *(int *)param_1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x544) != *(int *)(((unsigned char *)param_1) + 4)) {
    *(int *)(((unsigned char *)self) + 0x544) = *(int *)(((unsigned char *)param_1) + 4);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x548) != *(float *)(((unsigned char *)param_1) + 8)) {
    *(float *)(((unsigned char *)self) + 0x548) = *(float *)(((unsigned char *)param_1) + 8);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x54c) != *(float *)(((unsigned char *)param_1) + 0xc)) {
    *(float *)(((unsigned char *)self) + 0x54c) = *(float *)(((unsigned char *)param_1) + 0xc);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x550) != *(float *)(((unsigned char *)param_1) + 0x10)) {
    *(float *)(((unsigned char *)self) + 0x550) = *(float *)(((unsigned char *)param_1) + 0x10);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x554) != *(float *)(((unsigned char *)param_1) + 0x14)) {
    *(float *)(((unsigned char *)self) + 0x554) = *(float *)(((unsigned char *)param_1) + 0x14);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x558) != *(float *)(((unsigned char *)param_1) + 0x18)) {
    *(float *)(((unsigned char *)self) + 0x558) = *(float *)(((unsigned char *)param_1) + 0x18);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x55c) != *(float *)(((unsigned char *)param_1) + 0x1c)) {
    *(float *)(((unsigned char *)self) + 0x55c) = *(float *)(((unsigned char *)param_1) + 0x1c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x560) != *(float *)(((unsigned char *)param_1) + 0x20)) {
    *(float *)(((unsigned char *)self) + 0x560) = *(float *)(((unsigned char *)param_1) + 0x20);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x564) != *(float *)(((unsigned char *)param_1) + 0x24)) {
    *(float *)(((unsigned char *)self) + 0x564) = *(float *)(((unsigned char *)param_1) + 0x24);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x568) != *(float *)(((unsigned char *)param_1) + 0x28)) {
    *(float *)(((unsigned char *)self) + 0x568) = *(float *)(((unsigned char *)param_1) + 0x28);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x56c) != *(float *)(((unsigned char *)param_1) + 0x2c)) {
    *(float *)(((unsigned char *)self) + 0x56c) = *(float *)(((unsigned char *)param_1) + 0x2c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x570) != *(int *)(((unsigned char *)param_1) + 0x30)) {
    *(int *)(((unsigned char *)self) + 0x570) = *(int *)(((unsigned char *)param_1) + 0x30);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x574) != *(float *)(((unsigned char *)param_1) + 0x34)) {
    *(float *)(((unsigned char *)self) + 0x574) = *(float *)(((unsigned char *)param_1) + 0x34);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x578) != *(float *)(((unsigned char *)param_1) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x578) = *(float *)(((unsigned char *)param_1) + 0x38);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x57c) != *(float *)(((unsigned char *)param_1) + 0x3c)) {
    *(float *)(((unsigned char *)self) + 0x57c) = *(float *)(((unsigned char *)param_1) + 0x3c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x580) != *(float *)(((unsigned char *)param_1) + 0x40)) {
    *(float *)(((unsigned char *)self) + 0x580) = *(float *)(((unsigned char *)param_1) + 0x40);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x584) != *(float *)(((unsigned char *)param_1) + 0x44)) {
    *(float *)(((unsigned char *)self) + 0x584) = *(float *)(((unsigned char *)param_1) + 0x44);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x588) != *(float *)(((unsigned char *)param_1) + 0x48)) {
    *(float *)(((unsigned char *)self) + 0x588) = *(float *)(((unsigned char *)param_1) + 0x48);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x58c) != *(float *)(((unsigned char *)param_1) + 0x4c)) {
    *(float *)(((unsigned char *)self) + 0x58c) = *(float *)(((unsigned char *)param_1) + 0x4c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x590) != *(float *)(((unsigned char *)param_1) + 0x50)) {
    *(float *)(((unsigned char *)self) + 0x590) = *(float *)(((unsigned char *)param_1) + 0x50);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (((unsigned char *)self)[0x59e] != *(unsigned char *)(((unsigned char *)param_1) + 0x5e)) {
    ((unsigned char *)self)[0x59e] = *(unsigned char *)(((unsigned char *)param_1) + 0x5e);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (((unsigned char *)self)[0x59c] != *(unsigned char *)(((unsigned char *)param_1) + 0x5c)) {
    ((unsigned char *)self)[0x59c] = *(unsigned char *)(((unsigned char *)param_1) + 0x5c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (((unsigned char *)self)[0x59d] != *(unsigned char *)(((unsigned char *)param_1) + 0x5d)) {
    ((unsigned char *)self)[0x59d] = *(unsigned char *)(((unsigned char *)param_1) + 0x5d);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x594) != *(int *)(((unsigned char *)param_1) + 0x54)) {
    *(int *)(((unsigned char *)self) + 0x594) = *(int *)(((unsigned char *)param_1) + 0x54);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x598) != *(int *)(((unsigned char *)param_1) + 0x58)) {
    *(int *)(((unsigned char *)self) + 0x598) = *(int *)(((unsigned char *)param_1) + 0x58);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x5a0) != *(float *)(((unsigned char *)param_1) + 0x60)) {
    *(float *)(((unsigned char *)self) + 0x5a0) = *(float *)(((unsigned char *)param_1) + 0x60);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x5a4) != *(float *)(((unsigned char *)param_1) + 100)) {
    *(float *)(((unsigned char *)self) + 0x5a4) = *(float *)(((unsigned char *)param_1) + 100);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x5a8) != *(float *)(((unsigned char *)param_1) + 0x68)) {
    *(float *)(((unsigned char *)self) + 0x5a8) = *(float *)(((unsigned char *)param_1) + 0x68);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5ac) != *(int *)(((unsigned char *)param_1) + 0x6c)) {
    *(int *)(((unsigned char *)self) + 0x5ac) = *(int *)(((unsigned char *)param_1) + 0x6c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5b0) != *(int *)(((unsigned char *)param_1) + 0x70)) {
    *(int *)(((unsigned char *)self) + 0x5b0) = *(int *)(((unsigned char *)param_1) + 0x70);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5b4) != *(int *)(((unsigned char *)param_1) + 0x74)) {
    *(int *)(((unsigned char *)self) + 0x5b4) = *(int *)(((unsigned char *)param_1) + 0x74);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5b8) != *(int *)(((unsigned char *)param_1) + 0x78)) {
    *(int *)(((unsigned char *)self) + 0x5b8) = *(int *)(((unsigned char *)param_1) + 0x78);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x5bc) != *(float *)(((unsigned char *)param_1) + 0x7c)) {
    *(float *)(((unsigned char *)self) + 0x5bc) = *(float *)(((unsigned char *)param_1) + 0x7c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5c0) != *(int *)(((unsigned char *)param_1) + 0x80)) {
    *(int *)(((unsigned char *)self) + 0x5c0) = *(int *)(((unsigned char *)param_1) + 0x80);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5c4) != *(int *)(((unsigned char *)param_1) + 0x84)) {
    *(int *)(((unsigned char *)self) + 0x5c4) = *(int *)(((unsigned char *)param_1) + 0x84);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5c8) != *(int *)(((unsigned char *)param_1) + 0x88)) {
    *(int *)(((unsigned char *)self) + 0x5c8) = *(int *)(((unsigned char *)param_1) + 0x88);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(float *)(((unsigned char *)self) + 0x5cc) != *(float *)(((unsigned char *)param_1) + 0x8c)) {
    *(float *)(((unsigned char *)self) + 0x5cc) = *(float *)(((unsigned char *)param_1) + 0x8c);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  if (*(int *)(((unsigned char *)self) + 0x5d0) != *(int *)(((unsigned char *)param_1) + 0x90)) {
    *(int *)(((unsigned char *)self) + 0x5d0) = *(int *)(((unsigned char *)param_1) + 0x90);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x5d4) = 0x1;
  }
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_setState(0x309fb4UL, (void *)static_cast<void (*)(CustomSprite *, State *)>(&ss_CustomSprite_setState));
