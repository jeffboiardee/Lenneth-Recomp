#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsDLCVoiceCollectionAvailableForPurchase @ 0x4254f8

/* CVPDataBase_IsDLCVoiceCollectionAvailableForPurchase() */

uint CVPDataBase_IsDLCVoiceCollectionAvailableForPurchase(void)

{
  uint uVar1;
  
  uVar1 = (decltype(uVar1))CVPDataBase_IsVoiceCollectionRate100();
  return ~uVar1 & 1;
}


static lift_fn_register lift_reg_CVPDataBase_IsDLCVoiceCollectionAvailableForPurchase(0x3254f8UL, (void *)static_cast<uint (*)()>(&CVPDataBase_IsDLCVoiceCollectionAvailableForPurchase));
