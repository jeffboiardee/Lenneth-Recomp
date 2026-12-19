#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// checkCtrlV @ 0x4ab894

/* FLabel_checkCtrlV(char const*&, float&, float&) */

void __thiscall FLabel_checkCtrlV(FLabel *self,char **param_1,float *param_2,float *param_3)

{
  short sVar1;
  ulong uVar2;
  char *pcVar3;
  ulong local_28;
  
  pcVar3 = (char *)(*param_1);
  sVar1 = CONCAT11(*pcVar3,pcVar3[1]);
  if (sVar1 == 0x7769) {
    *param_1 = pcVar3 + 2;
    *param_2 = (float)(int)((uint)(byte)pcVar3[3] + (uint)(byte)pcVar3[2] * 10 + -0x210);
  }
  else {
    if (sVar1 != 0x6865) {
      if (sVar1 != 0x636f) {
        return;
      }
      *param_1 = pcVar3 + 2;
      local_28 = (ulong)*(uint6 *)(pcVar3 + 2);
      uVar2 = strtoul((char *)&local_28,(char **)0x0,0x10);
      *(uint *)(((unsigned char *)self) + 0x70) = (uint)uVar2 & 0xffffff;
      pcVar3 = (char *)(*param_1 + 6);
      goto LAB_004ab974;
    }
    *param_1 = pcVar3 + 2;
    *param_3 = (float)(int)((uint)(byte)pcVar3[3] + (uint)(byte)pcVar3[2] * 10 + -0x210);
  }
  pcVar3 = (char *)(*param_1 + 2);
LAB_004ab974:
  *param_1 = pcVar3;
  return;
}


static lift_fn_register lift_reg_FLabel_checkCtrlV(0x3ab894UL, (void *)static_cast<void (*)(FLabel *, char **, float *, float *)>(&FLabel_checkCtrlV));
