#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4af320

/* WindowManager_WINDOW_DATA_setVisible(bool) */

void __thiscall WindowManager_WINDOW_DATA_setVisible(WINDOW_DATA *self,bool param_1)

{
  bool bVar1;
  int iVar2;
  ScrollModule *this_00;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  float fVar6;
  
  iVar2 = *(int *)(((unsigned char *)self) + 0xf4);
  if (iVar2 < 3) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x10) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x10),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x18) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x18),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x20) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x20),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x28) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x28),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x30) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x30),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x38) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x38),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x40) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x40),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x48) + 0x160), *(long **)(((unsigned char *)self) + (long)iVar2 * 0x40 + 0x48),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xd0) + 0x160), *(long **)(((unsigned char *)self) + 0xd0),param_1);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xd8) + 0x160), *(long **)(((unsigned char *)self) + 0xd8),param_1);
  }
  this_00 = (ScrollModule *)(*(ScrollModule **)(((unsigned char *)self) + 0x108));
  if (this_00 != (ScrollModule *)0x0) {
    lVar3 = *(long *)(((unsigned char *)self) + 0x110);
    if (*(long *)(((unsigned char *)self) + 0x118) != lVar3) {
      uVar4 = 0;
      uVar5 = 1;
      do {
        WindowManager_BUTTON_DATA_setVisible((BUTTON_DATA *)(lVar3 + uVar4 * 0x48),param_1);
        lVar3 = *(long *)(((unsigned char *)self) + 0x110);
        bVar1 = uVar5 < (ulong)((*(long *)(((unsigned char *)self) + 0x118) - lVar3 >> 3) * -0x71c71c71c71c71c7);
        uVar4 = uVar5;
        uVar5 = (ulong)((int)uVar5 + 1);
      } while (bVar1);
      this_00 = (ScrollModule *)(*(ScrollModule **)(((unsigned char *)self) + 0x108));
      if (this_00 == (ScrollModule *)0x0) goto LAB_004af490;
    }
    fVar6 = 1.0;
    if (!param_1) {
      fVar6 = 0.0;
    }
    ScrollModule_setScrollBarAlpha(this_00,fVar6);
  }
LAB_004af490:
  ((unsigned char *)self)[0x101] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_setVisible(0x3af320UL, (void *)static_cast<void (*)(WINDOW_DATA *, bool)>(&WindowManager_WINDOW_DATA_setVisible));
