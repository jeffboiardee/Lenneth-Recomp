#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_bgr @ 0x96fbb4

void lift_c_png_do_bgr(int *param_1,undefined1 *param_2) LIFT_C_LABEL("png_do_bgr");
void lift_c_png_do_bgr(int *param_1,undefined1 *param_2)

{
  undefined1 *puVar1;
  int iVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 *puVar6;
  
  bVar3 = *(byte *)(param_1 + 4);
  if ((bVar3 >> 1 & 1) != 0) {
    iVar2 = *param_1;
    if (*(char *)((long)param_1 + 0x11) == '\b') {
      if (bVar3 == 2) {
        if (iVar2 != 0) {
          puVar6 = (undefined1 *)(param_2);
          do {
            uVar4 = *puVar6;
            puVar1 = (undefined1 *)(puVar6 + 3);
            *puVar6 = puVar6[2];
            puVar6[2] = uVar4;
            puVar6 = (undefined1 *)(puVar1);
          } while (puVar1 != param_2 + ((ulong)(iVar2 - 1) + 1) * 3);
          return;
        }
      }
      else if ((bVar3 == 6) && (iVar2 != 0)) {
        puVar6 = (undefined1 *)(param_2);
        do {
          uVar4 = *puVar6;
          puVar1 = (undefined1 *)(puVar6 + 4);
          *puVar6 = puVar6[2];
          puVar6[2] = uVar4;
          puVar6 = (undefined1 *)(puVar1);
        } while (puVar1 != param_2 + ((ulong)(iVar2 - 1) + 1) * 4);
        return;
      }
    }
    else if (*(char *)((long)param_1 + 0x11) == '\x10') {
      if (bVar3 == 2) {
        if (iVar2 != 0) {
          puVar6 = (undefined1 *)(param_2);
          do {
            uVar4 = *puVar6;
            puVar1 = (undefined1 *)(puVar6 + 6);
            uVar5 = puVar6[1];
            *puVar6 = puVar6[4];
            puVar6[4] = uVar4;
            puVar6[1] = puVar6[5];
            puVar6[5] = uVar5;
            puVar6 = (undefined1 *)(puVar1);
          } while (puVar1 != param_2 + ((ulong)(iVar2 - 1) + 1) * 6);
          return;
        }
      }
      else if ((bVar3 == 6) && (iVar2 != 0)) {
        puVar6 = (undefined1 *)(param_2);
        do {
          uVar4 = *puVar6;
          puVar1 = (undefined1 *)(puVar6 + 8);
          uVar5 = puVar6[1];
          *puVar6 = puVar6[4];
          puVar6[4] = uVar4;
          puVar6[1] = puVar6[5];
          puVar6[5] = uVar5;
          puVar6 = (undefined1 *)(puVar1);
        } while (puVar1 != param_2 + ((ulong)(iVar2 - 1) + 1) * 8);
        return;
      }
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_bgr_86fbb4(0x86fbb4UL, (void *)static_cast<void (*)(int *, undefined1 *)>(&lift_c_png_do_bgr));
