#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free_data @ 0x95116c

/* WARNING: Type propagation algorithm not settling */

void lift_c_png_free_data(long param_1,long param_2,uint param_3,uint param_4) LIFT_C_LABEL("png_free_data");
void lift_c_png_free_data(long param_1,long param_2,uint param_3,uint param_4)

{
  undefined8 *puVar1;
  uint uVar2;
  long lVar3;
  uint uVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  
  if (param_1 == 0) {
    return;
  }
  if (param_2 == 0) {
    return;
  }
  lVar3 = *(long *)(param_2 + 0xa0);
  uVar4 = *(uint *)(param_2 + 0x11c);
  if ((lVar3 != 0) && ((uVar4 & 0x4000 & param_3) != 0)) {
    if (param_4 == 0xffffffff) {
      if (0 < *(int *)(param_2 + 0x94)) {
        lVar7 = 0;
        iVar5 = 0;
        do {
          lVar3 = lVar3 + lVar7;
          iVar5 = iVar5 + 1;
          lVar7 = lVar7 + 0x38;
          png_free(param_1,*(undefined8 *)(lVar3 + 8));
          lVar3 = *(long *)(param_2 + 0xa0);
        } while (iVar5 < *(int *)(param_2 + 0x94));
      }
      png_free(param_1);
      *(undefined8 *)(param_2 + 0xa0) = 0;
      uVar4 = *(uint *)(param_2 + 0x11c);
      *(undefined4 *)(param_2 + 0x94) = 0;
      uVar2 = param_3 & 0x2000 & uVar4;
      goto joined_r0x009511e8;
    }
    png_free(param_1,*(undefined8 *)(lVar3 + (long)(int)param_4 * 0x38 + 8));
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(undefined8 *)(*(long *)(param_2 + 0xa0) + (long)(int)param_4 * 0x38 + 8) = 0;
  }
  uVar2 = param_3 & 0x2000 & uVar4;
joined_r0x009511e8:
  if (uVar2 == 0) {
    uVar2 = param_3 & 0x100 & uVar4;
  }
  else {
    png_free(param_1,*(undefined8 *)(param_2 + 0xb8));
    *(undefined8 *)(param_2 + 0xb8) = 0;
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffffffef;
    uVar2 = param_3 & 0x100 & uVar4;
  }
  if (uVar2 == 0) {
    uVar2 = param_3 & 0x80 & uVar4;
  }
  else {
    png_free(param_1,*(undefined8 *)(param_2 + 0x140));
    png_free(param_1,*(undefined8 *)(param_2 + 0x148));
    *(undefined8 *)(param_2 + 0x140) = 0;
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffffbfff;
    *(undefined8 *)(param_2 + 0x148) = 0;
    uVar2 = param_3 & 0x80 & uVar4;
  }
  if (uVar2 == 0) {
    uVar2 = param_3 & 0x10 & uVar4;
  }
  else {
    png_free(param_1,*(undefined8 *)(param_2 + 0xf8));
    png_free(param_1,*(undefined8 *)(param_2 + 0x108));
    *(undefined8 *)(param_2 + 0xf8) = 0;
    lVar3 = *(long *)(param_2 + 0x110);
    *(undefined8 *)(param_2 + 0x108) = 0;
    if (lVar3 != 0) {
      if (*(char *)(param_2 + 0x119) != '\0') {
        lVar7 = 0;
        iVar5 = 0;
        do {
          puVar1 = (undefined8 *)(lVar3 + lVar7);
          iVar5 = iVar5 + 1;
          lVar7 = lVar7 + 8;
          png_free(param_1,*puVar1);
          lVar3 = *(long *)(param_2 + 0x110);
        } while (iVar5 < (int)(uint)*(byte *)(param_2 + 0x119));
      }
      png_free(param_1);
      *(undefined8 *)(param_2 + 0x110) = 0;
    }
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xfffffbff;
    uVar2 = param_3 & 0x10 & uVar4;
  }
  if (uVar2 != 0) {
    png_free(param_1,*(undefined8 *)(param_2 + 0x80));
    png_free(param_1,*(undefined8 *)(param_2 + 0x88));
    *(undefined8 *)(param_2 + 0x80) = 0;
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(undefined8 *)(param_2 + 0x88) = 0;
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffffefff;
  }
  lVar3 = *(long *)(param_2 + 0x130);
  if ((lVar3 != 0) && ((param_3 & 0x20 & uVar4) != 0)) {
    if (param_4 == 0xffffffff) {
      if (*(int *)(param_2 + 0x138) != 0) {
        if (0 < *(int *)(param_2 + 0x138)) {
          lVar7 = 0;
          iVar5 = 0;
          do {
            iVar5 = iVar5 + 1;
            png_free(param_1,*(undefined8 *)(lVar3 + lVar7));
            lVar3 = *(long *)(param_2 + 0x130) + lVar7;
            lVar7 = lVar7 + 0x20;
            png_free(param_1,*(undefined8 *)(lVar3 + 0x10));
            lVar3 = *(long *)(param_2 + 0x130);
          } while (iVar5 < *(int *)(param_2 + 0x138));
        }
        png_free(param_1);
        *(undefined8 *)(param_2 + 0x130) = 0;
        uVar4 = *(uint *)(param_2 + 0x11c);
        *(undefined4 *)(param_2 + 0x138) = 0;
      }
      *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffffdfff;
    }
    else {
      uVar6 = -(ulong)(param_4 >> 0x1f) & 0xffffffe000000000 | (ulong)param_4 << 5;
      png_free(param_1,*(undefined8 *)(lVar3 + uVar6));
      png_free(param_1,*(undefined8 *)(*(long *)(param_2 + 0x130) + uVar6 + 0x10));
      lVar3 = *(long *)(param_2 + 0x130);
      uVar4 = *(uint *)(param_2 + 0x11c);
      *(undefined8 *)(lVar3 + uVar6) = 0;
      *(undefined8 *)(lVar3 + uVar6 + 0x10) = 0;
    }
  }
  lVar3 = *(long *)(param_2 + 0x120);
  if ((lVar3 != 0) && ((param_3 & 0x200 & uVar4) != 0)) {
    if (param_4 == 0xffffffff) {
      if (*(int *)(param_2 + 0x128) != 0) {
        if (0 < *(int *)(param_2 + 0x128)) {
          lVar7 = 0;
          iVar5 = 0;
          do {
            lVar3 = lVar3 + lVar7;
            iVar5 = iVar5 + 1;
            lVar7 = lVar7 + 0x20;
            png_free(param_1,*(undefined8 *)(lVar3 + 8));
            lVar3 = *(long *)(param_2 + 0x120);
          } while (iVar5 < *(int *)(param_2 + 0x128));
        }
        png_free(param_1);
        *(undefined8 *)(param_2 + 0x120) = 0;
        uVar4 = *(uint *)(param_2 + 0x11c);
        *(undefined4 *)(param_2 + 0x128) = 0;
      }
    }
    else {
      uVar6 = -(ulong)(param_4 >> 0x1f) & 0xffffffe000000000 | (ulong)param_4 << 5;
      png_free(param_1,*(undefined8 *)(lVar3 + uVar6 + 8));
      uVar4 = *(uint *)(param_2 + 0x11c);
      *(undefined8 *)(*(long *)(param_2 + 0x120) + uVar6 + 8) = 0;
    }
  }
  if ((param_3 & 8 & uVar4) == 0) {
    uVar2 = param_3 & 0x1000 & uVar4;
  }
  else {
    png_free(param_1,*(undefined8 *)(param_2 + 0xf0));
    *(undefined8 *)(param_2 + 0xf0) = 0;
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffffffbf;
    uVar2 = param_3 & 0x1000 & uVar4;
  }
  if (uVar2 == 0) {
    uVar2 = param_3 & 0x40 & uVar4;
  }
  else {
    png_free(param_1,*(undefined8 *)(param_2 + 0x18));
    *(undefined8 *)(param_2 + 0x18) = 0;
    uVar4 = *(uint *)(param_2 + 0x11c);
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xfffffff7;
    *(undefined2 *)(param_2 + 0x20) = 0;
    uVar2 = param_3 & 0x40 & uVar4;
  }
  if (uVar2 != 0) {
    lVar3 = *(long *)(param_2 + 0x150);
    if (lVar3 != 0) {
      if (*(int *)(param_2 + 4) != 0) {
        uVar6 = 0;
        do {
          lVar7 = uVar6 * 8;
          uVar4 = (int)uVar6 + 1;
          uVar6 = (ulong)uVar4;
          png_free(param_1,*(undefined8 *)(lVar3 + lVar7));
          lVar3 = *(long *)(param_2 + 0x150);
        } while (uVar4 < *(uint *)(param_2 + 4));
      }
      png_free(param_1);
      *(undefined8 *)(param_2 + 0x150) = 0;
      uVar4 = *(uint *)(param_2 + 0x11c);
    }
    *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) & 0xffff7fff;
  }
  if (param_4 != 0xffffffff) {
    param_3 = param_3 & 0xffffbddf;
  }
  *(uint *)(param_2 + 0x11c) = uVar4 & (param_3 ^ 0xffffffff);
  return;
}

static lift_fn_register lift_reg_lift_c_png_free_data_85116c(0x85116cUL, (void *)static_cast<void (*)(long, long, uint, uint)>(&lift_c_png_free_data));
