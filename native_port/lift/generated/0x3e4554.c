#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_003e51a8(char *, unsigned long, long, const char *);
// LoadSSBP @ 0x3e4554

/* CSprSSBP_LoadSSBP(char const*, int) */

undefined8 __thiscall CSprSSBP_LoadSSBP(CSprSSBP *self,char *param_1,int param_2)

{
  FUN_003e51a8((char *)(((unsigned char *)self) + 0x11), (unsigned)(0x80), (long)(param_2), (const char *)(param_1));
  *(int *)(((unsigned char *)self) + 0xc) = param_2;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x91) = 0x1;
  return 0xffffffff;
}


static lift_fn_register lift_reg_CSprSSBP_LoadSSBP(0x2e4554UL, (void *)static_cast<undefined8 (*)(CSprSSBP *, char *, int)>(&CSprSSBP_LoadSSBP));
