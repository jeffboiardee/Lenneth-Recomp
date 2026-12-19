#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_008f750c(undefined8 param_1,long param_2,long param_3) LIFT_C_LABEL("FUN_008f750c");
// FT_Done_Face @ 0x8f7648

undefined8 FT_Done_Face(long param_1)

{
  int iVar1;
  long lVar2;
  long lVar3;
  undefined8 uVar4;
  
  if ((param_1 == 0) || (lVar3 = *(long *)(param_1 + 0xb0), lVar3 == 0)) {
    return 0x23;
  }
  iVar1 = *(int *)(*(long *)(param_1 + 0xf0) + 0x6c) + -1;
  *(int *)(*(long *)(param_1 + 0xf0) + 0x6c) = iVar1;
  if (iVar1 < 1) {
    uVar4 = *(undefined8 *)(lVar3 + 0x10);
    lVar2 = (decltype(lVar2))FT_List_Find(lVar3 + 0x20,param_1);
    if (lVar2 == 0) {
      return 0x23;
    }
    FT_List_Remove(lVar3 + 0x20,lVar2);
    ft_mem_free(uVar4,lVar2);
    FUN_008f750c((undefined8)(uVar4), (long)(param_1), (long)(lVar3));
  }
  return 0;
}


static lift_fn_register lift_reg_FT_Done_Face(0x7f7648UL, (void *)static_cast<undefined8 (*)(long)>(&FT_Done_Face));
