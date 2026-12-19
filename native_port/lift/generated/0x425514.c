#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsDLCVoiceAndMovieCollectionAvailableForPurchase @ 0x425514

/* CVPDataBase_IsDLCVoiceAndMovieCollectionAvailableForPurchase() */

uint CVPDataBase_IsDLCVoiceAndMovieCollectionAvailableForPurchase(void)

{
  uint uVar1;
  ulong uVar2;
  
  uVar2 = (decltype(uVar2))CVPDataBase_IsVoiceCollectionRate100();
  if ((uVar2 & 1) == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = (decltype(uVar1))CVPDataBase_IsMovieCollectionRate100();
    uVar1 = uVar1 ^ 1;
  }
  return uVar1 & 1;
}


static lift_fn_register lift_reg_CVPDataBase_IsDLCVoiceAndMovieCollectionAvailableForPurchase(0x325514UL, (void *)static_cast<uint (*)()>(&CVPDataBase_IsDLCVoiceAndMovieCollectionAvailableForPurchase));
