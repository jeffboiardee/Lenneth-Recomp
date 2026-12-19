#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_input_controller @ 0x3b8490

void thunk_0x3b8490__0x3b8490(void);
void thunk_0x3b8490__0x3b8490(void)

{
  lift_icall((void *)&PTR_jinit_input_controller_00bafad8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8490(0x2b8490UL, (void *)static_cast<void (*)()>(&thunk_0x3b8490__0x3b8490));
