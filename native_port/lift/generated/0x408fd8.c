#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// indexOfPart @ 0x408fd8

/* ss_Player_indexOfPart(char const*) const */

ulong __thiscall ss_Player_indexOfPart(Player *self,char *param_1)

{
  int iVar1;
  ulong uVar2;
  long lVar3;
  long lVar4;
  int *piVar5;
  
  lVar3 = (long)*(short *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38) + 0xc);
  if (0 < lVar3) {
    uVar2 = 0;
    lVar4 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
    piVar5 = (int *)(lVar4 + *(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38) + 4));
    do {
      iVar1 = strcmp(param_1,(char *)(lVar4 + *piVar5));
      if (iVar1 == 0) goto LAB_00409040;
      uVar2 = uVar2 + 1;
      piVar5 = (int *)(piVar5 + 7);
    } while ((long)uVar2 < lVar3);
  }
  uVar2 = 0xffffffff;
LAB_00409040:
  return uVar2 & 0xffffffff;
}


static lift_fn_register lift_reg_ss_Player_indexOfPart(0x308fd8UL, (void *)static_cast<ulong (*)(Player *, char *)>(&ss_Player_indexOfPart));
