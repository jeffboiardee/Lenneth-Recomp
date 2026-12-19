#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_destroy_gamma_table @ 0x955b54

void lift_c_png_destroy_gamma_table(long param_1) LIFT_C_LABEL("png_destroy_gamma_table");
void lift_c_png_destroy_gamma_table(long param_1)

{
  int iVar1;
  bool bVar2;
  long lVar3;
  long lVar4;
  
  png_free(param_1,*(undefined8 *)(param_1 + 0x2f0));
  lVar3 = *(long *)(param_1 + 0x2f8);
  *(undefined8 *)(param_1 + 0x2f0) = 0;
  if (lVar3 != 0) {
    iVar1 = 1 << (ulong)(8U - *(int *)(param_1 + 0x2e8) & 0x1f);
    if (0 < iVar1) {
      lVar4 = 0;
      do {
        png_free(param_1,*(undefined8 *)(lVar3 + lVar4));
        bVar2 = lVar4 != (ulong)(iVar1 - 1) * 8;
        lVar3 = *(long *)(param_1 + 0x2f8);
        lVar4 = lVar4 + 8;
      } while (bVar2);
    }
    png_free(param_1);
    *(undefined8 *)(param_1 + 0x2f8) = 0;
  }
  png_free(param_1,*(undefined8 *)(param_1 + 0x300));
  *(undefined8 *)(param_1 + 0x300) = 0;
  png_free(param_1,*(undefined8 *)(param_1 + 0x308));
  *(undefined8 *)(param_1 + 0x308) = 0;
  lVar3 = *(long *)(param_1 + 0x310);
  if (lVar3 != 0) {
    iVar1 = 1 << (ulong)(8U - *(int *)(param_1 + 0x2e8) & 0x1f);
    if (0 < iVar1) {
      lVar4 = 0;
      do {
        png_free(param_1,*(undefined8 *)(lVar3 + lVar4));
        bVar2 = lVar4 != (ulong)(iVar1 - 1) * 8;
        lVar3 = *(long *)(param_1 + 0x310);
        lVar4 = lVar4 + 8;
      } while (bVar2);
    }
    png_free(param_1);
    *(undefined8 *)(param_1 + 0x310) = 0;
  }
  lVar3 = *(long *)(param_1 + 0x318);
  if (lVar3 != 0) {
    iVar1 = 1 << (ulong)(8U - *(int *)(param_1 + 0x2e8) & 0x1f);
    if (0 < iVar1) {
      lVar4 = 0;
      do {
        png_free(param_1,*(undefined8 *)(lVar3 + lVar4));
        bVar2 = lVar4 != (ulong)(iVar1 - 1) * 8;
        lVar3 = *(long *)(param_1 + 0x318);
        lVar4 = lVar4 + 8;
      } while (bVar2);
    }
    png_free(param_1);
    *(undefined8 *)(param_1 + 0x318) = 0;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_destroy_gamma_table_855b54(0x855b54UL, (void *)static_cast<void (*)(long)>(&lift_c_png_destroy_gamma_table));
