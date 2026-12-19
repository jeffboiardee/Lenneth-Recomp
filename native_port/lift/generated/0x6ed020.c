#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleNewGameDecision @ 0x6ed020

/* Title_TitleNewGameDecision(void*) */

void __thiscall Title_TitleNewGameDecision(Title *self,void *param_1)

{
  char cVar1;
  undefined *puVar2;
  undefined8 *puVar3;
  long lVar4;
  
  cVar1 = LIFT_DATA_PTR_BYTE(0xac04d0);
  lVar4 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  *(undefined4 *)(lVar4 + 0x504) = 0xffff001e;
  *(char *)(lVar4 + 0x5eb) = cVar1 + -4;
  *(undefined1 *)(lVar4 + 0x122d) = 1;
  puVar3 = (undefined8 *)Title_GetActionBuffer();
  puVar2 = (decltype(puVar2))lift_load(&PTR_FieldMove_00bc3898, 0, 8);
  *(undefined4 *)(puVar3 + 2) = 0;
  *puVar3 = (undefined8)(puVar2);
  Camp_FadeInit(1,0x3c);
  lift_fcall(0x3fe820UL, 2U, (short)0, (unsigned short)0x7f40);  // PlaySE(unsigned, short, unsigned short)
  return;
}


static lift_fn_register lift_reg_Title_TitleNewGameDecision(0x5ed020UL, (void *)static_cast<void (*)(Title *, void *)>(&Title_TitleNewGameDecision));
