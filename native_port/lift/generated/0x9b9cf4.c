#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateReset2 @ 0x9b9cf4

undefined8 lift_c_inflateReset2(long param_1,uint param_2) LIFT_C_LABEL("inflateReset2");
undefined8 lift_c_inflateReset2(long param_1,uint param_2)

{
  undefined8 uVar1;
  uint uVar2;
  long lVar3;
  int iVar4;
  
  if ((param_1 != 0) && (lVar3 = *(long *)(param_1 + 0x38), lVar3 != 0)) {
    if ((int)param_2 < 0) {
      uVar2 = -param_2;
      iVar4 = 0;
    }
    else {
      iVar4 = ((int)param_2 >> 4) + 1;
      uVar2 = param_2 & 0xf;
      if (0x2f < (int)param_2) {
        uVar2 = param_2;
      }
    }
    if ((uVar2 - 8 < 8) || (uVar2 == 0)) {
      if ((*(long *)(lVar3 + 0x40) != 0) && (uVar2 != *(uint *)(lVar3 + 0x30))) {
        lift_icall((void *)(param_1 + 0x48), *(undefined8 *)(param_1 + 0x50));
        *(undefined8 *)(lVar3 + 0x40) = 0;
      }
      *(int *)(lVar3 + 8) = iVar4;
      *(uint *)(lVar3 + 0x30) = uVar2;
      uVar1 = (decltype(uVar1))inflateReset(param_1);
      return uVar1;
    }
  }
  return 0xfffffffe;
}

static lift_fn_register lift_reg_lift_c_inflateReset2_8b9cf4(0x8b9cf4UL, (void *)static_cast<undefined8 (*)(long, uint)>(&lift_c_inflateReset2));
