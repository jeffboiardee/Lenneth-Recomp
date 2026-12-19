#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsDLCBuy @ 0x421d98

/* CVPDataBase_IsDLCBuy(int) const */

bool __thiscall CVPDataBase_IsDLCBuy(CVPDataBase *self,int param_1)

{
  long lVar1;
  
  if (*(int *)lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8) == param_1) {
    lVar1 = 0;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x98) == param_1) {
    lVar1 = 1;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x130) == param_1) {
    lVar1 = 2;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x1c8) == param_1) {
    lVar1 = 3;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x260) == param_1) {
    lVar1 = 4;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x2f8) == param_1) {
    lVar1 = 5;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x390) == param_1) {
    lVar1 = 6;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x428) == param_1) {
    lVar1 = 7;
  }
  else if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x4c0) == param_1) {
    lVar1 = 8;
  }
  else {
    if (*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x558) != param_1) {
      return false;
    }
    lVar1 = 9;
  }
  return *(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + lVar1 * 0x98 + 0x50) == 1;
}


static lift_fn_register lift_reg_CVPDataBase_IsDLCBuy(0x321d98UL, (void *)static_cast<bool (*)(CVPDataBase *, int)>(&CVPDataBase_IsDLCBuy));
