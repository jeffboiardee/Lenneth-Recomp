#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getEffectBuffer @ 0x405300

/* ss_SS5Manager_getEffectBuffer() */

undefined8 __thiscall ss_SS5Manager_getEffectBuffer(SS5Manager *self)

{
  int iVar1;
  undefined8 uVar2;
  ulong uVar3;
  
  uVar3 = *(long *)(((unsigned char *)self) + 0x18) - *(long *)(((unsigned char *)self) + 0x10);
  if (0 < (long)uVar3) {
    iVar1 = *(int *)(((unsigned char *)self) + 0x28);
    if ((long)iVar1 < (long)(uVar3 >> 3)) {
      uVar2 = *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x10) + (long)iVar1 * 8);
      *(int *)(((unsigned char *)self) + 0x28) = iVar1 + 1;
      return uVar2;
    }
  }
  return 0;
}


static lift_fn_register lift_reg_ss_SS5Manager_getEffectBuffer(0x305300UL, (void *)static_cast<undefined8 (*)(SS5Manager *)>(&ss_SS5Manager_getEffectBuffer));
