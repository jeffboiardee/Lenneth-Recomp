#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseSpecialSelecter @ 0x451e24

/* CMenuBattleMain_CloseSpecialSelecter() */

void __thiscall CMenuBattleMain_CloseSpecialSelecter(CMenuBattleMain *self)

{
  if (*(CUISpecialScreen **)(((unsigned char *)self) + 0xc0) == (CUISpecialScreen *)0x0) {
    return;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1d0) = 0x0;
  CUISpecialScreen_Finish(*(CUISpecialScreen **)(((unsigned char *)self) + 0xc0));
  return;
}


static lift_fn_register lift_reg_CMenuBattleMain_CloseSpecialSelecter(0x351e24UL, (void *)static_cast<void (*)(CMenuBattleMain *)>(&CMenuBattleMain_CloseSpecialSelecter));
