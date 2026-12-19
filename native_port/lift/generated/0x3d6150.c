#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unzGoToNextFile64 @ 0x3d6150

void thunk_0x3d6150(void *param_1,unz_file_info64_s *param_2,char *param_3,ulong param_4)

{
  lift_icall((void *)&PTR_unzGoToNextFile64_00bbe938, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6150(0x2d6150UL, (void *)static_cast<void (*)(void *, unz_file_info64_s *, char *, ulong)>(&thunk_0x3d6150));
