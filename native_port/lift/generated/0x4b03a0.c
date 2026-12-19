#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// faceNameFromFileNo @ 0x4b03a0

/* WindowManager_WindowFace_faceNameFromFileNo(unsigned int) */

void __thiscall WindowManager_WindowFace_faceNameFromFileNo(WindowFace *self,uint param_1)

{
  long lVar1;
  void *extraout_x1;
  undefined8 *in_x8;
  long lVar2;
    alignas(8) unsigned char frame_40[0x18];
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  lVar2 = (long)(int)((unsigned char *)self) + -0xce3;
  if ((uint)lVar2 < 0xcf) {
    lift_string_lift_string(((lift_string *)frame_40),*(char **)((*(unsigned char **)&PTR_s_faceNames_00bc40c8) + lVar2 * 8));
                    /* try { // try from 004b03f0 to 004b03fb has its CatchHandler @ 004b0430 */
    fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_40),extraout_x1);
    if (((byte)((unsigned char *)frame_40)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_40 + 0x10))));
    }
  }
  else {
    *in_x8 = (undefined8)(0);
    in_x8[1] = (undefined8)(0);
    in_x8[2] = (undefined8)(0);
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WindowFace_faceNameFromFileNo(0x3b03a0UL, (void *)static_cast<void (*)(WindowFace *, uint)>(&WindowManager_WindowFace_faceNameFromFileNo));
