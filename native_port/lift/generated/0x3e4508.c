#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_003e51a8(char *, unsigned long, long, const char *);
// CSprSSBP @ 0x3e4508

/* CSprSSBP_CSprSSBP(char const*, int) */

void __thiscall CSprSSBP_CSprSSBP(CSprSSBP *self,char *param_1,int param_2)

{
  CSprSSBP_init(self);
  FUN_003e51a8((char *)(((unsigned char *)self) + 0x11), (unsigned)(0x80), (long)(0), (const char *)(param_1));
  *(int *)(((unsigned char *)self) + 0xc) = param_2;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x91) = 0x1;
  return;
}

static lift_fn_register lift_reg_CSprSSBP_CSprSSBP_2e4508(0x2e4508UL, (void *)static_cast<void (*)(CSprSSBP *, char *, int)>(&CSprSSBP_CSprSSBP));
