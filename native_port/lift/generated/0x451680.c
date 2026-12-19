#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenSpecialSelecter @ 0x451680

/* CMenuBattleMain_OpenSpecialSelecter() */

void __thiscall CMenuBattleMain_OpenSpecialSelecter(CMenuBattleMain *self)

{
  if (*(CUISpecialScreen **)(((unsigned char *)self) + 0xc0) == (CUISpecialScreen *)0x0) {
    return;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1d0) = 0x1;
  CUISpecialScreen_Start(*(CUISpecialScreen **)(((unsigned char *)self) + 0xc0));
  return;
}


static lift_fn_register lift_reg_CMenuBattleMain_OpenSpecialSelecter(0x351680UL, (void *)static_cast<void (*)(CMenuBattleMain *)>(&CMenuBattleMain_OpenSpecialSelecter));
