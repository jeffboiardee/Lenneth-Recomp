#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsDLCMovieCollectionAvailableForPurchase @ 0x4254dc

/* CVPDataBase_IsDLCMovieCollectionAvailableForPurchase() */

uint CVPDataBase_IsDLCMovieCollectionAvailableForPurchase(void)

{
  uint uVar1;
  
  uVar1 = (decltype(uVar1))CVPDataBase_IsMovieCollectionRate100();
  return ~uVar1 & 1;
}


static lift_fn_register lift_reg_CVPDataBase_IsDLCMovieCollectionAvailableForPurchase(0x3254dcUL, (void *)static_cast<uint (*)()>(&CVPDataBase_IsDLCMovieCollectionAvailableForPurchase));
