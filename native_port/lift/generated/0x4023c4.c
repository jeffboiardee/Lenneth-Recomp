#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMultiInputDatas @ 0x4023c4

/* fine_lib_Lib_MultiInput_getMultiInputDatas() */

undefined8 __thiscall fine_lib_Lib_MultiInput_getMultiInputDatas(Lib_MultiInput *self)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (**(int **)(((unsigned char *)self) + 0x20) == 0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 8) = 0;
    **(undefined4 **)(((unsigned char *)self) + 0x18) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 4) = 0;
  }
  else {
    uVar1 = **(undefined4 **)(((unsigned char *)self) + 0x38);
    uVar2 = (*(undefined4 **)(((unsigned char *)self) + 0x38))[1];
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 8) = 1;
    **(undefined4 **)(((unsigned char *)self) + 0x18) = uVar1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 4) = uVar2;
  }
  if (*(int *)(*(long *)(((unsigned char *)self) + 0x20) + 4) == 0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x14) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0xc) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x10) = 0;
  }
  else {
    uVar1 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 8);
    uVar2 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0xc);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x14) = 1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0xc) = uVar1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x10) = uVar2;
  }
  if (*(int *)(*(long *)(((unsigned char *)self) + 0x20) + 8) == 0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x20) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x18) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x1c) = 0;
  }
  else {
    uVar1 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0x10);
    uVar2 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0x14);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x20) = 1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x18) = uVar1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x1c) = uVar2;
  }
  if (*(int *)(*(long *)(((unsigned char *)self) + 0x20) + 0xc) == 0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x2c) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x24) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x28) = 0;
  }
  else {
    uVar1 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0x18);
    uVar2 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0x1c);
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x2c) = 1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x24) = uVar1;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x28) = uVar2;
  }
  if (*(int *)(*(long *)(((unsigned char *)self) + 0x20) + 0x10) == 0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x38) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x30) = 0;
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x34) = 0;
    return *(undefined8 *)(((unsigned char *)self) + 0x18);
  }
  uVar1 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0x20);
  uVar2 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x38) + 0x24);
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x38) = 1;
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x30) = uVar1;
  *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x18) + 0x34) = uVar2;
  return *(undefined8 *)(((unsigned char *)self) + 0x18);
}


static lift_fn_register lift_reg_fine_lib_Lib_MultiInput_getMultiInputDatas(0x3023c4UL, (void *)static_cast<undefined8 (*)(Lib_MultiInput *)>(&fine_lib_Lib_MultiInput_getMultiInputDatas));
