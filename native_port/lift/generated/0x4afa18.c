#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createFaceData @ 0x4afa18

/* WindowManager_createFaceData(int) */

void __thiscall WindowManager_createFaceData(WindowManager *self,int param_1)

{
  if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x74] == '\0') {
    return;
  }
  WindowFace_set((WindowFace *)(((unsigned char *)self) + 0x28),param_1,*(Node **)(((unsigned char *)self) + 0x18));
  return;
}


static lift_fn_register lift_reg_WindowManager_createFaceData(0x3afa18UL, (void *)static_cast<void (*)(WindowManager *, int)>(&WindowManager_createFaceData));
