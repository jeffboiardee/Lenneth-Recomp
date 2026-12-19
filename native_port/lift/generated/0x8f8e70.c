#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FT_Done_Library @ 0x8f8e70

undefined8 FT_Done_Library(undefined8 *param_1)

{
  int iVar1;
  long lVar2;
  undefined8 *puVar3;
  uint uVar4;
  undefined8 *puVar5;
  ulong *puVar6;
  uint uVar7;
  undefined8 uVar8;
  char *__s2;
  long lVar9;
  char *local_10 [2];
  
  if (param_1 == (undefined8 *)0x0) {
    return 0x21;
  }
  iVar1 = *(int *)(param_1 + 0x2d);
  *(int *)(param_1 + 0x2d) = iVar1 + -1;
  if (0 < iVar1 + -1) {
    return 0;
  }
  uVar8 = *param_1;
  uVar7 = *(uint *)((long)param_1 + 0x14);
  local_10[1] = (char *)0x0;
  lVar9 = 0;
  local_10[0] = "type42";
  do {
    if (uVar7 != 0) {
      puVar5 = (undefined8 *)(param_1 + 3);
      uVar4 = 0;
      __s2 = (char *)(*(char **)((long)local_10 + lVar9));
      do {
        puVar3 = (undefined8 *)*puVar5;
        puVar6 = (ulong *)*puVar3;
        if ((((__s2 == (char *)0x0) || (iVar1 = strcmp((char *)puVar6[2],__s2), iVar1 == 0)) &&
            ((*puVar6 & 1) != 0)) && (lVar2 = puVar3[4], lVar2 != 0)) {
          do {
            FT_Done_Face(*(undefined8 *)(lVar2 + 0x10));
            lVar2 = puVar3[4];
          } while (lVar2 != 0);
          uVar7 = *(uint *)((long)param_1 + 0x14);
        }
        uVar4 = uVar4 + 1;
        puVar5 = (undefined8 *)(puVar5 + 1);
      } while (uVar4 < uVar7);
    }
    lVar9 = lVar9 + 8;
  } while (lVar9 != 0x10);
  while (uVar7 != 0) {
    FT_Remove_Module(param_1,param_1[(ulong)(uVar7 - 1) + 3]);
    uVar7 = *(uint *)((long)param_1 + 0x14);
  }
  ft_mem_free(uVar8,param_1[0x27]);
  param_1[0x27] = 0;
  param_1[0x28] = 0;
  ft_mem_free(uVar8,param_1);
  return 0;
}


static lift_fn_register lift_reg_FT_Done_Library(0x7f8e70UL, (void *)static_cast<undefined8 (*)(undefined8 *)>(&FT_Done_Library));
