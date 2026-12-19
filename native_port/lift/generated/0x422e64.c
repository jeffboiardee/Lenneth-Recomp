#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCeraficGateEnable @ 0x422e64

/* CVPDataBase_IsCeraficGateEnable() const */

undefined8 __thiscall CVPDataBase_IsCeraficGateEnable(CVPDataBase *self)

{
  ushort uVar1;
  
  if (((unsigned char *)self)[0x9c8] != (unsigned char)0x0) {
    uVar1 = *(ushort *)(*(long *)(((unsigned char *)self) + 0x9b8) + 0xc);
    if (uVar1 == 0x171) {
      return 1;
    }
    if (uVar1 - 0x3ef < 0x69) {
      return 1;
    }
    if (uVar1 == 0x3e9 && *(char *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x8f6) == '\x19') {
      return 1;
    }
  }
  if (((unsigned char *)self)[0x9c9] != (unsigned char)0x0) {
    uVar1 = *(ushort *)(*(long *)(((unsigned char *)self) + 0x9b8) + 0xe8);
    if (uVar1 == 0x171) {
      return 1;
    }
    if (uVar1 - 0x3ef < 0x69) {
      return 1;
    }
    if (uVar1 == 0x3e9 && *(char *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x2c5a) == '\x19') {
      return 1;
    }
  }
  if (((unsigned char *)self)[0x9ca] != (unsigned char)0x0) {
    uVar1 = *(ushort *)(*(long *)(((unsigned char *)self) + 0x9b8) + 0x1c4);
    if (uVar1 == 0x171) {
      return 1;
    }
    if (uVar1 - 0x3ef < 0x69) {
      return 1;
    }
    if (uVar1 == 0x3e9 && *(char *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x4fbe) == '\x19') {
      return 1;
    }
  }
  if (((unsigned char *)self)[0x9cb] != (unsigned char)0x0) {
    uVar1 = *(ushort *)(*(long *)(((unsigned char *)self) + 0x9b8) + 0x2a0);
    if (uVar1 == 0x171) {
      return 1;
    }
    if (uVar1 - 0x3ef < 0x69) {
      return 1;
    }
    if (uVar1 == 0x3e9 && *(char *)(*(long *)(((unsigned char *)self) + 0x9c0) + 0x7322) == '\x19') {
      return 1;
    }
  }
  return 0;
}


static lift_fn_register lift_reg_CVPDataBase_IsCeraficGateEnable(0x322e64UL, (void *)static_cast<undefined8 (*)(CVPDataBase *)>(&CVPDataBase_IsCeraficGateEnable));
