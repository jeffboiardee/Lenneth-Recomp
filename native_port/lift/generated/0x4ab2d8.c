#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resizeStringData @ 0x4ab2d8

/* FLabel_resizeStringData(unsigned long) */

void __thiscall FLabel_resizeStringData(FLabel *self,ulong param_1)

{
  FontCharManager *this_00;
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  
  lVar3 = *(long *)self;
  uVar1 = *(long *)(((unsigned char *)self) + 8) - lVar3 >> 3;
  if (param_1 < uVar1) {
    uVar2 = param_1;
    do {
      this_00 = (FontCharManager *)FontCharManager_getInstance();
      lVar3 = uVar2 * 8;
      FontCharManager_deleteData(this_00,*(CHAR_DATA **)(*(long *)((unsigned char *)self) + lVar3));
      uVar2 = uVar2 + 1;
      *(undefined8 *)(*(long *)((unsigned char *)self) + lVar3) = 0;
      lVar3 = *(long *)self;
      uVar1 = *(long *)(((unsigned char *)self) + 8) - lVar3 >> 3;
    } while (uVar2 < uVar1);
  }
  if (uVar1 < param_1) {
    lift_vector_append<CHAR_DATA*>((void
              *)self,param_1 - uVar1);
    return;
  }
  if (uVar1 != param_1) {
    *(ulong *)(((unsigned char *)self) + 8) = lVar3 + param_1 * 8;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_resizeStringData(0x3ab2d8UL, (void *)static_cast<void (*)(FLabel *, ulong)>(&FLabel_resizeStringData));
