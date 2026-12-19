#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_CPKManager @ 0x402e60

/* fine_lib_Lib_CPKManager_Lib_CPKManager() */

void __thiscall fine_lib_Lib_CPKManager_Lib_CPKManager(Lib_CPKManager *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x80) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x94) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x90) = 2;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CPKManager_Lib_CPKManager(0x302e60UL, (void *)static_cast<void (*)(Lib_CPKManager *)>(&fine_lib_Lib_CPKManager_Lib_CPKManager));
