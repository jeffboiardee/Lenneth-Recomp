#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// moveImage @ 0x4f6a10

/* XpPs1VRam_moveImage(PS1_RECT const*, int, int) */

undefined8 XpPs1VRam_moveImage(PS1_RECT *param_1,int param_2,int param_3)

{
  int iVar1;
  short sVar2;
  int iVar3;
  long lVar4;
  undefined *puVar5;
  int iVar6;
  undefined2 local_60;
  undefined2 local_5e;
  undefined2 local_5c;
  short local_5a;
  long local_58;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_gTPage_00bbfda0, 0, 8);
  lVar4 = tpidr_el0;
  local_58 = *(long *)(lVar4 + 0x28);
  local_5a = *(short *)(((unsigned char *)param_1) + 6);
  if (0 < local_5a) {
    iVar6 = (int)*(short *)(((unsigned char *)param_1) + 2);
    iVar1 = param_2 + param_3 * 0x400;
    iVar3 = (int)*(short *)(((unsigned char *)param_1) + 2) << 10;
    sVar2 = *(short *)(((unsigned char *)param_1) + 4);
    while( true ) {
      if ((long)sVar2 != 0) {
        memmove(puVar5 + (long)iVar1 * 2,puVar5 + (long)(iVar3 + *(short *)param_1) * 2,
                (long)sVar2 << 1);
      }
      local_5a = *(short *)(((unsigned char *)param_1) + 6);
      iVar6 = iVar6 + 1;
      iVar1 = iVar1 + 0x400;
      iVar3 = iVar3 + 0x400;
      if ((int)local_5a + (int)*(short *)(((unsigned char *)param_1) + 2) <= iVar6) break;
      sVar2 = *(short *)(((unsigned char *)param_1) + 4);
    }
  }
  local_60 = (undefined2)param_2;
  local_5e = (undefined2)param_3;
  local_5c = *(undefined2 *)(((unsigned char *)param_1) + 4);
  xpLibgpu_TPageClutCacheClear((PS1_RECT *)&local_60);
  if (*(long *)(lVar4 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return 0;
}


static lift_fn_register lift_reg_XpPs1VRam_moveImage(0x3f6a10UL, (void *)static_cast<undefined8 (*)(PS1_RECT *, int, int)>(&XpPs1VRam_moveImage));
