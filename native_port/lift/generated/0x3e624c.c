#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_003e51a8(char *, unsigned long, long, const char *);
// checkConfig @ 0x3e624c

/* CSprSSBP_StInfoSSAE_checkConfig(char const*, char*) */

void __thiscall CSprSSBP_StInfoSSAE_checkConfig(StInfoSSAE *self,char *param_1,char *param_2)

{
  long lVar1;
  int iVar2;
  size_t sVar3;
  ulong uVar4;
  char acStack_1d8 [64];
  char *local_198 [32];
  char local_98 [64];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  sVar3 = strlen(param_2);
  FUN_003e51a8((char *)(local_98), (unsigned)(0x40), (long)(0), (const char *)(param_2));
  iVar2 = 0;
  uVar4 = 0;
  if (sVar3 != 0) goto LAB_003e62d8;
  do {
    local_98[uVar4] = '\0';
    local_198[iVar2] = local_98 + uVar4 + 1;
    iVar2 = iVar2 + 1;
    do {
      uVar4 = uVar4 + 1;
      if (sVar3 < uVar4) {
        if (0 < iVar2) {
          iVar2 = atoi(local_198[0]);
          FUN_003e51a8((char *)(acStack_1d8), (unsigned)(0x40), (long)(0), (const char *)(param_1));
          CSprSSBP_StInfoSSAE_setFontConfig(self,acStack_1d8,
                        (StFontLabel *)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d0),iVar2);
        }
        if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
          __stack_chk_fail();
        }
        return;
      }
      if (uVar4 == sVar3) break;
LAB_003e62d8:
    } while (param_2[uVar4] != ',');
  } while( true );
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_checkConfig(0x2e624cUL, (void *)static_cast<void (*)(StInfoSSAE *, char *, char *)>(&CSprSSBP_StInfoSSAE_checkConfig));
