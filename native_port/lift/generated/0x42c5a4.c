#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuOption @ 0x42c5a4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOption_CMenuOption() */

void __thiscall CMenuOption_CMenuOption(CMenuOption *self)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc3a80, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009dd348, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009dd340, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined **)self = puVar3 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 400) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x194) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x198) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x18c) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar1;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 0042c604 to 0042c60f has its CatchHandler @ 0042c638 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x184) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x17c) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuOption_CMenuOption(0x32c5a4UL, (void *)static_cast<void (*)(CMenuOption *)>(&CMenuOption_CMenuOption));
