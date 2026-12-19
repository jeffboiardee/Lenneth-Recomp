#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// genrand_uint32 @ 0x4107d8

/* CMersenneTwister_genrand_uint32() */

uint __thiscall CMersenneTwister_genrand_uint32(CMersenneTwister *self)

{
  long *plVar1;
  ulong *puVar2;
  uint uVar3;
  long lVar4;
  int iVar5;
  ulong uVar6;
  int iVar7;
  int iVar8;
  ulong uVar9;
  ulong local_28 [3];
  
  lVar4 = tpidr_el0;
  local_28[2] = *(long *)(lVar4 + 0x28);
  local_28[0] = 0;
  local_28[1] = (long)*(int *)(((unsigned char *)self) + 8);
  iVar8 = *(int *)(((unsigned char *)self) + 0x38);
  iVar7 = *(int *)self;
  if (iVar7 <= iVar8) {
    if (iVar8 == iVar7 + 1) {
      **(undefined8 **)(((unsigned char *)self) + 0x20) = 0x1571;
      iVar7 = *(int *)self;
      *(undefined4 *)(((unsigned char *)self) + 0x38) = 1;
      if (1 < iVar7) {
        iVar8 = 1;
        do {
          plVar1 = (long *)(*(long *)(((unsigned char *)self) + 0x20) + (long)iVar8 * 8);
          uVar9 = plVar1[-1];
          *plVar1 = (long)iVar8 + (uVar9 ^ uVar9 >> 0x1e) * 0x6c078965;
          *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + (long)*(int *)(((unsigned char *)self) + 0x38) * 8) =
               (ulong)*(uint *)(*(long *)(((unsigned char *)self) + 0x20) + (long)*(int *)(((unsigned char *)self) + 0x38) * 8);
          iVar7 = *(int *)self;
          iVar8 = *(int *)(((unsigned char *)self) + 0x38) + 1;
          *(int *)(((unsigned char *)self) + 0x38) = iVar8;
        } while (iVar8 < iVar7);
      }
    }
    iVar5 = *(int *)(((unsigned char *)self) + 4);
    if (iVar5 < iVar7) {
      uVar9 = 0;
      do {
        iVar7 = (int)uVar9;
        puVar2 = (ulong *)(*(long *)(((unsigned char *)self) + 0x20) + uVar9 * 8);
        uVar9 = uVar9 + 1;
        uVar6 = *(ulong *)(((unsigned char *)self) + 0x18) & puVar2[1] | *(ulong *)(((unsigned char *)self) + 0x10) & *puVar2;
        *puVar2 = local_28[uVar6 & 1] ^
                  *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + (long)(iVar7 + iVar5) * 8) ^ uVar6 >> 1;
        iVar7 = *(int *)self;
        iVar5 = *(int *)(((unsigned char *)self) + 4);
      } while ((long)uVar9 < (long)(iVar7 - iVar5));
    }
    else {
      uVar9 = 0;
    }
    uVar3 = iVar7 - 1;
    if ((int)uVar9 < (int)uVar3) {
      uVar9 = uVar9 & 0xffffffff;
      do {
        iVar8 = (int)uVar9;
        puVar2 = (ulong *)(*(long *)(((unsigned char *)self) + 0x20) + uVar9 * 8);
        uVar9 = uVar9 + 1;
        uVar6 = *(ulong *)(((unsigned char *)self) + 0x18) & puVar2[1] | *(ulong *)(((unsigned char *)self) + 0x10) & *puVar2;
        *puVar2 = *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + (long)(iVar8 + (iVar5 - iVar7)) * 8) ^
                  uVar6 >> 1 ^ local_28[uVar6 & 1];
        iVar7 = *(int *)self;
        iVar5 = *(int *)(((unsigned char *)self) + 4);
        uVar3 = iVar7 - 1;
      } while ((int)uVar9 < (int)uVar3);
    }
    puVar2 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x20));
    uVar9 = -(ulong)(uVar3 >> 0x1f) & 0xfffffff800000000 | (ulong)uVar3 << 3;
    iVar8 = 0;
    uVar6 = *(ulong *)(((unsigned char *)self) + 0x18) & *puVar2 |
            *(ulong *)(((unsigned char *)self) + 0x10) & *(ulong *)((long)puVar2 + uVar9);
    *(ulong *)((long)puVar2 + uVar9) = puVar2[iVar5 + -1] ^ uVar6 >> 1 ^ local_28[uVar6 & 1];
    *(undefined4 *)(((unsigned char *)self) + 0x38) = 0;
  }
  *(int *)(((unsigned char *)self) + 0x38) = iVar8 + 1;
  uVar9 = *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + (long)iVar8 * 8);
  if (*(long *)(lVar4 + 0x28) != local_28[2]) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  uVar9 = uVar9 ^ uVar9 >> 0xb;
  uVar9 = ((uint)uVar9 & 0x13a58ad) << 7 ^ uVar9;
  uVar9 = (ulong)(uint)((int)uVar9 << 0xf) & 0xefc60000 ^ uVar9;
  return (uint)(uVar9 >> 0x12) ^ (uint)uVar9;
}


static lift_fn_register lift_reg_CMersenneTwister_genrand_uint32(0x3107d8UL, (void *)static_cast<uint (*)(CMersenneTwister *)>(&CMersenneTwister_genrand_uint32));
