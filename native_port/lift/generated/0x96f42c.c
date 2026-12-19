#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_swap @ 0x96f42c

void lift_c_png_do_swap(int *param_1,undefined1 *param_2) LIFT_C_LABEL("png_do_swap");
void lift_c_png_do_swap(int *param_1,undefined1 *param_2)

{
  uint uVar1;
  uint uVar2;
  undefined1 *puVar3;
  uint uVar4;
  uint uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  undefined1 uVar14;
  undefined1 uVar15;
  undefined1 uVar16;
  undefined1 uVar17;
  undefined1 uVar18;
  undefined1 uVar19;
  undefined1 uVar20;
  undefined1 uVar21;
  
  if ((*(char *)((long)param_1 + 0x11) == '\x10') &&
     (uVar2 = (uint)*(byte *)((long)param_1 + 0x12) * *param_1, uVar2 != 0)) {
    uVar1 = (uVar2 - 0x10 >> 4) + 1;
    uVar4 = uVar1 * 0x10;
    if (uVar2 - 1 < 0xf) {
      uVar4 = 0;
    }
    else {
      uVar5 = 0;
      puVar3 = (undefined1 *)(param_2);
      do {
        uVar6 = *puVar3;
        uVar7 = puVar3[2];
        uVar8 = puVar3[4];
        uVar9 = puVar3[6];
        uVar10 = puVar3[8];
        uVar11 = puVar3[10];
        uVar12 = puVar3[0xc];
        uVar13 = puVar3[0xe];
        uVar14 = puVar3[0x10];
        uVar15 = puVar3[0x12];
        uVar16 = puVar3[0x14];
        uVar17 = puVar3[0x16];
        uVar18 = puVar3[0x18];
        uVar19 = puVar3[0x1a];
        uVar20 = puVar3[0x1c];
        uVar21 = puVar3[0x1e];
        uVar5 = uVar5 + 1;
        *puVar3 = puVar3[1];
        puVar3[1] = uVar6;
        puVar3[2] = puVar3[3];
        puVar3[3] = uVar7;
        puVar3[4] = puVar3[5];
        puVar3[5] = uVar8;
        puVar3[6] = puVar3[7];
        puVar3[7] = uVar9;
        puVar3[8] = puVar3[9];
        puVar3[9] = uVar10;
        puVar3[10] = puVar3[0xb];
        puVar3[0xb] = uVar11;
        puVar3[0xc] = puVar3[0xd];
        puVar3[0xd] = uVar12;
        puVar3[0xe] = puVar3[0xf];
        puVar3[0xf] = uVar13;
        puVar3[0x10] = puVar3[0x11];
        puVar3[0x11] = uVar14;
        puVar3[0x12] = puVar3[0x13];
        puVar3[0x13] = uVar15;
        puVar3[0x14] = puVar3[0x15];
        puVar3[0x15] = uVar16;
        puVar3[0x16] = puVar3[0x17];
        puVar3[0x17] = uVar17;
        puVar3[0x18] = puVar3[0x19];
        puVar3[0x19] = uVar18;
        puVar3[0x1a] = puVar3[0x1b];
        puVar3[0x1b] = uVar19;
        puVar3[0x1c] = puVar3[0x1d];
        puVar3[0x1d] = uVar20;
        puVar3[0x1e] = puVar3[0x1f];
        puVar3[0x1f] = uVar21;
        puVar3 = (undefined1 *)(puVar3 + 0x20);
      } while (uVar5 < uVar1);
      param_2 = param_2 + (ulong)uVar4 * 2;
      if (uVar2 == uVar4) {
        return;
      }
    }
    uVar6 = *param_2;
    *param_2 = param_2[1];
    param_2[1] = uVar6;
    if (uVar4 + 1 < uVar2) {
      uVar6 = param_2[2];
      param_2[2] = param_2[3];
      param_2[3] = uVar6;
      if (uVar4 + 2 < uVar2) {
        uVar6 = param_2[4];
        param_2[4] = param_2[5];
        param_2[5] = uVar6;
        if (uVar4 + 3 < uVar2) {
          uVar6 = param_2[6];
          param_2[6] = param_2[7];
          param_2[7] = uVar6;
          if (uVar4 + 4 < uVar2) {
            uVar6 = param_2[8];
            param_2[8] = param_2[9];
            param_2[9] = uVar6;
            if (uVar4 + 5 < uVar2) {
              uVar6 = param_2[10];
              param_2[10] = param_2[0xb];
              param_2[0xb] = uVar6;
              if (uVar4 + 6 < uVar2) {
                uVar6 = param_2[0xc];
                param_2[0xc] = param_2[0xd];
                param_2[0xd] = uVar6;
                if (uVar4 + 7 < uVar2) {
                  uVar6 = param_2[0xe];
                  param_2[0xe] = param_2[0xf];
                  param_2[0xf] = uVar6;
                  if (uVar4 + 8 < uVar2) {
                    uVar6 = param_2[0x10];
                    param_2[0x10] = param_2[0x11];
                    param_2[0x11] = uVar6;
                    if (uVar4 + 9 < uVar2) {
                      uVar6 = param_2[0x12];
                      param_2[0x12] = param_2[0x13];
                      param_2[0x13] = uVar6;
                      if (uVar4 + 10 < uVar2) {
                        uVar6 = param_2[0x14];
                        param_2[0x14] = param_2[0x15];
                        param_2[0x15] = uVar6;
                        if (uVar4 + 0xb < uVar2) {
                          uVar6 = param_2[0x16];
                          param_2[0x16] = param_2[0x17];
                          param_2[0x17] = uVar6;
                          if (uVar4 + 0xc < uVar2) {
                            uVar6 = param_2[0x18];
                            param_2[0x18] = param_2[0x19];
                            param_2[0x19] = uVar6;
                            if (uVar4 + 0xd < uVar2) {
                              uVar6 = param_2[0x1a];
                              param_2[0x1a] = param_2[0x1b];
                              param_2[0x1b] = uVar6;
                              if (uVar4 + 0xe < uVar2) {
                                uVar6 = param_2[0x1c];
                                param_2[0x1c] = param_2[0x1d];
                                param_2[0x1d] = uVar6;
                                return;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_swap_86f42c(0x86f42cUL, (void *)static_cast<void (*)(int *, undefined1 *)>(&lift_c_png_do_swap));
