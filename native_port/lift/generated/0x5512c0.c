#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetHeroineFileNo @ 0x5512c0

/* GetHeroineFileNo(int) */

int GetHeroineFileNo(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  
  sVar3 = *(short *)((*(unsigned char **)&PTR_MapTable_00bc4bc0) + (long)param_1 * 10);
  iVar1 = sVar3 + -0x1278;
  iVar4 = sVar3 + -0xe14;
  if (iVar4 < 0) {
    iVar4 = 0xe14 - sVar3;
  }
  if (iVar1 < 0) {
    iVar1 = 0x1278 - sVar3;
  }
  iVar5 = (int)*(short *)((long)((*(unsigned char **)&PTR_MapTable_00bc4bc0) + (long)param_1 * 10) + 8);
  iVar2 = iVar5 + 0x464;
  if (iVar4 <= iVar1) {
    iVar2 = iVar5;
  }
  return iVar2;
}


static lift_fn_register lift_reg_GetHeroineFileNo(0x4512c0UL, (void *)static_cast<int (*)(int)>(&GetHeroineFileNo));
