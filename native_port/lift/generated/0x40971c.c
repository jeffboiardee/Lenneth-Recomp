#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPartCell @ 0x40971c

/* ss_Player_setPartCell(lift_string const&, lift_string const&,
   lift_string
   const&) */

void __thiscall
ss_Player_setPartCell(Player *self,void *param_1,void *param_2,void *param_3)

{
  ulong uVar1;
  alignas(8) unsigned char bVar2[0x18];
  alignas(8) unsigned char bVar3[0x18];
  short sVar4;
  int iVar5;
  int iVar6;
  void *__s1;
  void *pbVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  int *piVar12;
  
  lVar11 = *(long *)(((unsigned char *)self) + 0x518);
  if (lVar11 != 0) {
    lift_store(&bVar2, (uint64_t)(*(uint64_t *)param_2));
    lVar9 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
    uVar1 = (ulong)((byte)lift_load(&bVar2, 0, 1) >> 1);
    if (((byte)lift_load(&bVar2, 0, 1) & 1) != 0) {
      uVar1 = *(ulong *)((char *)param_2 + 8);
    }
    if (uVar1 != 0) {
      lift_store(&bVar3, (uint64_t)(*(uint64_t *)param_3));
      uVar1 = (ulong)((byte)lift_load(&bVar3, 0, 1) >> 1);
      if (((byte)lift_load(&bVar3, 0, 1) & 1) != 0) {
        uVar1 = *(ulong *)((char *)param_3 + 8);
      }
      if ((uVar1 != 0) && (sVar4 = *(short *)(lVar9 + 0x1c), 0 < (long)sVar4)) {
        pbVar7 = (void *)(*(void **)((char *)param_3 + 0x10));
        __s1 = (void *)(*(void **)((char *)param_2 + 0x10));
        if (((byte)lift_load(&bVar3, 0, 1) & 1) == 0) {
          pbVar7 = (void *)((char *)param_3 + 1);
        }
        lVar10 = 0;
        if (((byte)lift_load(&bVar2, 0, 1) & 1) == 0) {
          __s1 = (void *)((char *)param_2 + 1);
        }
        piVar12 = (int *)(*(int *)(lVar9 + 0x10) + lVar9 + 4);
        do {
          iVar5 = strcmp((char *)pbVar7,(char *)(lVar9 + piVar12[-1]));
          if ((iVar5 == 0) &&
             (iVar5 = strcmp((char *)__s1,(char *)(lVar9 + *(int *)(lVar9 + *piVar12))), iVar5 == 0)
             ) goto LAB_004097fc;
          lVar10 = lVar10 + 1;
          piVar12 = (int *)(piVar12 + 0xb);
        } while (lVar10 < sVar4);
      }
    }
    lVar10 = 0xffffffff;
LAB_004097fc:
    lVar11 = *(long *)(lVar11 + 0x38);
    lVar8 = (long)*(short *)(lVar11 + 0xc);
    if (0 < lVar8) {
      iVar5 = *(int *)(lVar11 + 4);
      pbVar7 = (void *)(*(void **)((char *)param_1 + 0x10));
      lVar11 = 0;
      if (((byte)*(byte *)param_1 & 1) == 0) {
        pbVar7 = (void *)((char *)param_1 + 1);
      }
      do {
        iVar6 = strcmp((char *)(lVar9 + *(int *)(lVar9 + iVar5 +
                                                (long)*(int *)(((unsigned char *)self) + lVar11 * 4 + 0xf60) * 0x1c)),
                       (char *)pbVar7);
        if (iVar6 == 0) {
          *(int *)(((unsigned char *)self) + lVar11 * 4 + 0x760) = (int)lVar10;
          return;
        }
        lVar11 = lVar11 + 1;
      } while (lVar11 < lVar8);
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setPartCell(0x30971cUL, (void *)static_cast<void (*)(Player *, void *, void *, void *)>(&ss_Player_setPartCell));
