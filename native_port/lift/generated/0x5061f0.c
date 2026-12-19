#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// MARUButtonProcess @ 0x5061f0

/* MARUButtonProcess(windowdata_tag*, int, int, int, int) */

void MARUButtonProcess(windowdata_tag *param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  
  iVar1 = param_5 + 2;
  if (*(short *)(((unsigned char *)param_1) + 0x10) == 0 || 0x1f < param_3) {
    iVar1 = param_5;
  }
  SystemCharOut(param_2,param_4 + 4,iVar1 + -7,(uint)(byte)((unsigned char *)param_1)[1]);
  if ((param_3 < 0x20) && (*(short *)(((unsigned char *)param_1) + 0x10) != 0)) {
    SystemCharOut(5,param_4,iVar1,(uint)(byte)((unsigned char *)param_1)[1]);
    ButtonPushEffect(param_1,param_4 + -4,iVar1,param_3);
    return;
  }
  SystemCharOut(4,param_4,iVar1,(uint)(byte)((unsigned char *)param_1)[1]);
  return;
}


static lift_fn_register lift_reg_MARUButtonProcess(0x4061f0UL, (void *)static_cast<void (*)(windowdata_tag *, int, int, int, int)>(&MARUButtonProcess));
