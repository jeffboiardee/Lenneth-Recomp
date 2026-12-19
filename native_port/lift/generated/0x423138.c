#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBookStoreURL @ 0x423138

/* CVPDataBase_getBookStoreURL() const */

void __thiscall CVPDataBase_getBookStoreURL(CVPDataBase *self)

{
  lift_string *in_x8;
  
  lift_string_lift_string(in_x8,"http://www.valkyrieprofile.com/LENNETH/guide/");
  return;
}


static lift_fn_register lift_reg_CVPDataBase_getBookStoreURL(0x323138UL, (void *)static_cast<void (*)(CVPDataBase *)>(&CVPDataBase_getBookStoreURL));
