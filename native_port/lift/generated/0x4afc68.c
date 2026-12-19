#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// showFaceData @ 0x4afc68

/* WindowManager_showFaceData(int, int, int, int, int, int) */

void __thiscall
WindowManager_showFaceData(WindowManager *self,int param_1,int param_2,int param_3,int param_4,int param_5,
          int param_6)

{
  if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x74] == '\0') {
    return;
  }
  WindowFace_show((WindowFace *)(((unsigned char *)self) + 0x28),param_1,param_2,param_3,param_4,param_5,param_6);
  return;
}


static lift_fn_register lift_reg_WindowManager_showFaceData(0x3afc68UL, (void *)static_cast<void (*)(WindowManager *, int, int, int, int, int, int)>(&WindowManager_showFaceData));
