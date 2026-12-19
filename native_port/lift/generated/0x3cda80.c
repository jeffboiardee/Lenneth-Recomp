#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithString @ 0x3cda80

void __thiscall
thunk_0x3cda80(LabelAtlas *self,void *param_1,Texture2D *param_2,int param_3,int param_4,
          int param_5)

{
  lift_icall((void *)&PTR_initWithString_00bba5d0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cda80(0x2cda80UL, (void *)static_cast<void (*)(LabelAtlas *, void *, Texture2D *, int, int, int)>(&thunk_0x3cda80));
