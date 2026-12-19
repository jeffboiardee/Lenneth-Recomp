#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// release @ 0x4e7854

/* XpTexClutMgr_Impl_release() */

extern "C" void XpTexClutMgr_Impl_release(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance__00bc2508, 0, 8);
  if (*(long **)lift_load(&PTR_s_instance__00bc2508, 0, 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(*(unsigned char **)&PTR_s_instance__00bc2508) + 8), *(long **)(*(unsigned char **)&PTR_s_instance__00bc2508));
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_release(0x3e7854UL, (void *)static_cast<void (*)()>(&XpTexClutMgr_Impl_release));
