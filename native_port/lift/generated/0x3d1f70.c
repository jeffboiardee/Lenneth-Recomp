#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_unknown_handling @ 0x3d1f70

void thunk_0x3d1f70__0x3d1f70(void);
void thunk_0x3d1f70__0x3d1f70(void)

{
  lift_icall((void *)&PTR_png_chunk_unknown_handling_00bbc848);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1f70(0x2d1f70UL, (void *)static_cast<void (*)()>(&thunk_0x3d1f70__0x3d1f70));
