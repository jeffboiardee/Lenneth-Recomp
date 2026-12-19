#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Finish @ 0x4487b0

/* CUISpecialScreen_Finish() */

void __thiscall CUISpecialScreen_Finish(CUISpecialScreen *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x94) = 0x1;
  return;
}


static lift_fn_register lift_reg_CUISpecialScreen_Finish(0x3487b0UL, (void *)static_cast<void (*)(CUISpecialScreen *)>(&CUISpecialScreen_Finish));
