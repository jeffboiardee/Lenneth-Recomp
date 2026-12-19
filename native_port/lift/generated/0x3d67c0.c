#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3d67c0

void lift_c_cocos2d_DrawPrimitives_init__0x3d67c0(void);
void lift_c_cocos2d_DrawPrimitives_init__0x3d67c0(void)

{
  lift_icall((void *)&PTR_init_00bbec70);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_DrawPrimitives_init__0x3d67c0(0x2d67c0UL, reinterpret_cast<void *>(&lift_c_cocos2d_DrawPrimitives_init__0x3d67c0));
