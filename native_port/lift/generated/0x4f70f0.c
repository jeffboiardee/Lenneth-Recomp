#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCh @ 0x4f70f0

/* XpFont_drawCh(unsigned long*, unsigned char*&, float, float, float, unsigned int) */

void __thiscall
XpFont_drawCh(XpFont *self,ulong *param_1,uchar **param_2,float param_3,float param_4,float param_5
              ,uint param_6)

{
  XpFont_drawCh(self,param_1,param_2,param_3,param_4,param_5,param_5,param_6);
  return;
}


static lift_fn_register lift_reg_XpFont_drawCh(0x3f70f0UL, (void *)static_cast<void (*)(XpFont *, ulong *, uchar **, float, float, float, uint)>(&XpFont_drawCh));
