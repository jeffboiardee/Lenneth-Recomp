#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleMainPloDecision @ 0x6e9c74

/* Title_TitleMainPloDecision(void*) */

void __thiscall Title_TitleMainPloDecision(Title *self,void *param_1)

{
  undefined *puVar1;
  long lVar2;
  undefined8 *puVar3;
  
  lVar2 = (decltype(lVar2))Title_SearchActionBuffer((_func_void_ACTIONDATA_ptr *)lift_load(&PTR_TitleOut_00bc5e18, 0, 8));
  if (lVar2 != 0) {
    *(undefined1 *)(lVar2 + 0x52) = 1;
  }
  *(undefined4 *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x504) = 0xffff0003;
  puVar3 = (undefined8 *)Title_GetActionBuffer();
  puVar1 = (decltype(puVar1))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  *puVar3 = (undefined8)(lift_load(&PTR_FieldMove_00bc3898, 0, 8));
  *(undefined4 *)(puVar3 + 2) = 2;
  *(uint *)puVar1 = *(uint *)puVar1 | 0x2000;
  lift_fcall(0x3fe820UL,2U,(short)0,(unsigned short)0x7f40);
  return;
}


static lift_fn_register lift_reg_Title_TitleMainPloDecision(0x5e9c74UL, (void *)static_cast<void (*)(Title *, void *)>(&Title_TitleMainPloDecision));
