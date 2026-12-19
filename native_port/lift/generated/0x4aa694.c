#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FLabel @ 0x4aa694

/* FLabel_FLabel() */

void __thiscall FLabel_FLabel(FLabel *self)

{
  undefined8 uVar1;
  undefined *puVar2;
  undefined8 uVar3;
  lift_vreg auVar4;
  
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8);
  auVar4 = NEON_fmov(0x3f800000,4);
  *(long *)(((unsigned char *)self) + 0x50) = LIFT_LANE(auVar4, 8, 8);
  *(long *)(((unsigned char *)self) + 0x48) = LIFT_LANE(auVar4, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&DAT_009e52a8, 0, 8);
  uVar3 = *(undefined8 *)puVar2;
  *(undefined2 *)(((unsigned char *)self) + 0x7c) = 0xff;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0x100000000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x88) = 0x3;
  *(undefined4 *)(((unsigned char *)self) + 0x8a) = 0x10001;
  *(undefined4 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = uVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = uVar3;
  *(undefined2 *)(((unsigned char *)self) + 0x8e) = 0;
  return;
}


static lift_fn_register lift_reg_FLabel_FLabel(0x3aa694UL, (void *)static_cast<void (*)(FLabel *)>(&FLabel_FLabel));
