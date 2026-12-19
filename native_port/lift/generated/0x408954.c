#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x408954

/* ss_Player_update(float) */

void __thiscall ss_Player_update(Player *self,float param_1)

{
  long *plVar1;
  long lVar2;
  long lVar3;
  
  lVar2 = *(long *)(((unsigned char *)self) + 0x538);
  if (*(char *)(lVar2 + 0x2c) != '\0') {
    if (0 < *(int *)(lVar2 + 0x28)) {
      lVar3 = 0;
      do {
        plVar1 = (long *)(*(long **)(*(long *)(lVar2 + 0x10) + lVar3 * 8));
        lift_icall((void *)(*plVar1 + 0x160), plVar1,0);
        lift_icall((void *)(*plVar1 + 0x268), plVar1,0);
        lVar3 = lVar3 + 1;
      } while (lVar3 < *(int *)(lVar2 + 0x28));
    }
    *(undefined4 *)(lVar2 + 0x28) = 0;
  }
  *(undefined1 *)(lVar2 + 0x2c) = 0;
  ss_Player_updateFrame(self,param_1);
  return;
}


static lift_fn_register lift_reg_ss_Player_update(0x308954UL, (void *)static_cast<void (*)(Player *, float)>(&ss_Player_update));
