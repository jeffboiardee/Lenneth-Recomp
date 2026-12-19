#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleWindowOut @ 0x6e8594
/* NOTE: hand-fixed: WindowProc is the byte behind the GOT slot (*puVar2), not the slot macro. */

/* Title_TitleWindowOut() */

void __thiscall Title_TitleWindowOut(Title *self)

{
  short sVar1;
  undefined *puVar2;
  windowdata_tag *pwVar3;
  int iVar4;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_WindowProc_00bc5800, 0, 8);
  MainWindowOut(*(windowdata_tag **)
                 ((*(unsigned char **)&PTR_TWindowDataTable_00bc1788) + (ulong)(byte)*puVar2 * 8),0,0);
  if (*puVar2 == '\x02') {
    if (((byte)(*(unsigned char **)&PTR_AllFlag1_00bc2158)[2] >> 5 & 1) == 0) {
      pwVar3 = (windowdata_tag *)lift_load(&PTR_WDContinueTitle_00bc26f0, 0, 8);
    }
    else {
      pwVar3 = (windowdata_tag *)lift_load(&PTR_WDSeraphicTitle_00bc18f8, 0, 8);
    }
    iVar4 = 0;
  }
  else {
    if (*puVar2 != '\x01') {
      return;
    }
    MainWindowOut((windowdata_tag *)lift_load(&PTR_WDNewGameBase_00bc39b0, 0, 8),0,2);
    sVar1 = *(short *)lift_load(&PTR_CommandCode_00bc04d0, 0, 8);
    if (sVar1 == 6) {
      pwVar3 = (windowdata_tag *)lift_load(&PTR_WDNewGameHard_00bc37b0, 0, 8);
    }
    else if (sVar1 == 5) {
      pwVar3 = (windowdata_tag *)lift_load(&PTR_WDNewGameNormal_00bc0648, 0, 8);
    }
    else {
      if (sVar1 != 4) {
        return;
      }
      pwVar3 = (windowdata_tag *)lift_load(&PTR_WDNewGameEasy_00bc0440, 0, 8);
    }
    iVar4 = 2;
  }
  MainWindowOut(pwVar3,0,iVar4);
  return;
}


static lift_fn_register lift_reg_Title_TitleWindowOut(0x5e8594UL, (void *)static_cast<void (*)(Title *)>(&Title_TitleWindowOut));
