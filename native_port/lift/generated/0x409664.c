#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPartVisible @ 0x409664

/* ss_Player_setPartVisible(lift_string const&, bool) */

void __thiscall ss_Player_setPartVisible(Player *self,void *param_1,bool param_2)

{
  int iVar1;
  int iVar2;
  long lVar3;
  void *__s2;
  long lVar4;
  long lVar5;
  
  if (*(long *)(((unsigned char *)self) + 0x518) != 0) {
    lVar3 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38);
    lVar4 = (long)*(short *)(lVar3 + 0xc);
    if (0 < lVar4) {
      iVar1 = *(int *)(lVar3 + 4);
      __s2 = (void *)(*(void **)((char *)param_1 + 0x10));
      lVar5 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
      lVar3 = 0;
      if (((byte)*(byte *)param_1 & 1) == 0) {
        __s2 = (void *)((char *)param_1 + 1);
      }
      do {
        iVar2 = strcmp((char *)(lVar5 + *(int *)(lVar5 + iVar1 +
                                                (long)*(int *)(((unsigned char *)self) + lVar3 * 4 + 0xf60) * 0x1c)),
                       (char *)__s2);
        if (iVar2 == 0) {
          ((unsigned char *)self)[lVar3 + 0x560] = (unsigned char)param_2;
          return;
        }
        lVar3 = lVar3 + 1;
      } while (lVar3 < lVar4);
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setPartVisible(0x309664UL, (void *)static_cast<void (*)(Player *, void *, bool)>(&ss_Player_setPartVisible));
