#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// precalculate2 @ 0x411b4c

/* ss_SsEffectEmitter_precalculate2() */

void __thiscall ss_SsEffectEmitter_precalculate2(SsEffectEmitter *self)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  long lVar6;
  void *pvVar7;
  void *pvVar8;
  ulong *puVar9;
  int iVar10;
  long lVar11;
  ulong uVar12;
  uint *puVar13;
  ulong uVar14;
  uint uVar15;
  ulong uVar16;
  int iVar17;
  int iVar18;
  size_t __n;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  int local_7c;
  long local_78;
  
  lVar6 = tpidr_el0;
  local_78 = *(long *)(lVar6 + 0x28);
  pvVar7 = *(void **)(((unsigned char *)self) + 0x1c0);
  *(undefined4 *)(((unsigned char *)self) + 0x180) = *(undefined4 *)(((unsigned char *)self) + 0x184);
  *(undefined8 *)(((unsigned char *)self) + 0x198) = *(undefined8 *)(((unsigned char *)self) + 400);
  *(undefined8 *)(((unsigned char *)self) + 0x1b0) = *(undefined8 *)(((unsigned char *)self) + 0x1a8);
  if (pvVar7 == (void *)0x0) {
    uVar16 = (ulong)*(int *)(((unsigned char *)self) + 0x78);
    uVar14 = uVar16 << 5;
    if (uVar16 >> 0x3b != 0) {
      uVar14 = 0xffffffffffffffff;
    }
    pvVar7 = operator_new__(uVar14);
    *(void **)(((unsigned char *)self) + 0x1c0) = pvVar7;
  }
  else {
    uVar16 = (ulong)*(int *)(((unsigned char *)self) + 0x78);
  }
  memset(pvVar7,0,uVar16 << 5);
  iVar10 = *(int *)(((unsigned char *)self) + 0x74);
  if (iVar10 < 1) {
    iVar10 = 1;
    *(undefined4 *)(((unsigned char *)self) + 0x74) = 1;
  }
  iVar4 = *(int *)(((unsigned char *)self) + 0x78);
  iVar5 = *(int *)(((unsigned char *)self) + 0x70);
  uVar15 = iVar4 * 8;
  if ((int)uVar15 < 0x41) {
    uVar15 = 0x40;
  }
  local_7c = (int)*(float *)(((unsigned char *)self) + 0x144);
  if (0 < iVar4) {
    iVar17 = 0;
    iVar18 = 1;
    if (0 < iVar10) goto LAB_00411c50;
    do {
      iVar17 = 0;
      local_7c = local_7c + *(int *)(((unsigned char *)self) + 0x70);
LAB_00411c50:
      do {
        piVar3 = (int *)(*(int **)(((unsigned char *)self) + 0x1b0));
        if (piVar3 == *(int **)(((unsigned char *)self) + 0x1b8)) {
          lift_vector_push_back<int>((void *)(((unsigned char *)self) + 0x1a8),&local_7c);
        }
        else {
          *piVar3 = local_7c;
          *(int **)(((unsigned char *)self) + 0x1b0) = piVar3 + 1;
        }
        if (*(int *)(((unsigned char *)self) + 0x78) <= iVar18) goto LAB_00411c9c;
        iVar17 = iVar17 + 1;
        iVar18 = iVar18 + 1;
      } while (iVar17 < *(int *)(((unsigned char *)self) + 0x74));
    } while( true );
  }
LAB_00411c9c:
  uVar20 = 0;
  uVar21 = (uint)((float)(iVar5 * iVar4) / (float)iVar10 + 0.5);
  do {
    puVar13 = (uint *)(*(uint **)(((unsigned char *)self) + 0x198));
    uVar2 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar2 = uVar2 ^ uVar2 >> 0x11;
    uVar2 = uVar2 ^ uVar2 << 0xf;
    uVar19 = (uint)(((float)(uVar2 >> 9 | 0x3f800000) + -1.0) * (float)*(int *)(((unsigned char *)self) + 0x80) +
                   (float)*(int *)(((unsigned char *)self) + 0x7c));
    uVar1 = uVar19;
    if ((int)uVar19 <= (int)uVar21) {
      uVar1 = uVar21;
    }
    *(uint *)(((unsigned char *)self) + 0x180) = uVar2;
    if (puVar13 == *(uint **)(((unsigned char *)self) + 0x1a0)) {
      pvVar7 = *(void **)(((unsigned char *)self) + 400);
      __n = (long)puVar13 - (long)pvVar7;
      uVar14 = ((long)__n >> 2) * -0x5555555555555555 + 1;
      if (0x1555555555555555 < uVar14) {
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar11 = (long)*(uint **)(((unsigned char *)self) + 0x1a0) - (long)pvVar7 >> 2;
      uVar16 = 0x1555555555555555;
      if ((ulong)(lVar11 * -0x5555555555555555) < 0xaaaaaaaaaaaaaaa) {
        uVar12 = lVar11 * 0x5555555555555556;
        uVar16 = uVar14;
        if (uVar14 <= uVar12) {
          uVar16 = uVar12;
        }
        if (uVar16 != 0) goto LAB_00411d88;
        pvVar8 = (void *)0x0;
      }
      else {
LAB_00411d88:
        pvVar8 = (decltype(pvVar8))lift_new(uVar16 * 0xc);
      }
      puVar13 = (uint *)((long)pvVar8 + ((long)__n >> 2) * 4);
      *puVar13 = uVar20;
      puVar13[1] = uVar19;
      puVar13[2] = uVar1;
      if (0 < (long)__n) {
        memcpy((void *)((long)puVar13 - __n),pvVar7,__n);
      }
      *(void **)(((unsigned char *)self) + 400) = (void *)((long)puVar13 - __n);
      *(uint **)(((unsigned char *)self) + 0x198) = puVar13 + 3;
      *(void **)(((unsigned char *)self) + 0x1a0) = (void *)((long)pvVar8 + uVar16 * 0xc);
      if (pvVar7 != (void *)0x0) {
        lift_delete(pvVar7);
      }
    }
    else {
      *puVar13 = uVar20;
      puVar13[1] = uVar19;
      puVar13[2] = uVar1;
      *(uint **)(((unsigned char *)self) + 0x198) = puVar13 + 3;
    }
    uVar20 = uVar20 + 1;
    if (uVar15 <= uVar20) {
      if (*(void **)(((unsigned char *)self) + 0x1d8) != (void *)0x0) {
        operator_delete__(*(void **)(((unsigned char *)self) + 0x1d8));
      }
      iVar10 = *(int *)(((unsigned char *)self) + 0x78);
      lVar11 = (long)iVar10;
      uVar15 = *(uint *)(((unsigned char *)self) + 0x184);
      uVar14 = lVar11 * 0x18;
      if ((ulong)(lVar11 * 3) >> 0x3d != 0) {
        uVar14 = 0xffffffffffffffff;
      }
      *(long *)(((unsigned char *)self) + 0x1d0) = lVar11;
      *(uint *)(((unsigned char *)self) + 0x180) = uVar15;
      *(long *)(((unsigned char *)self) + 0x210) = lVar11 * 3;
      puVar9 = (ulong *)(operator_new__(uVar14));
      *(ulong **)(((unsigned char *)self) + 0x1d8) = puVar9;
      if (iVar10 != 0) {
        uVar15 = uVar15 ^ uVar15 << 0xd;
        uVar15 = uVar15 ^ uVar15 >> 0x11;
        uVar15 = uVar15 ^ uVar15 << 0xf;
        *(uint *)(((unsigned char *)self) + 0x180) = uVar15;
        *puVar9 = (ulong)uVar15;
        if (1 < *(ulong *)(((unsigned char *)self) + 0x210)) {
          uVar14 = 1;
          do {
            uVar15 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
            uVar15 = uVar15 ^ uVar15 >> 0x11;
            uVar15 = uVar15 ^ uVar15 << 0xf;
            *(uint *)(((unsigned char *)self) + 0x180) = uVar15;
            *(ulong *)(*(long *)(((unsigned char *)self) + 0x1d8) + uVar14 * 8) = (ulong)uVar15;
            uVar14 = uVar14 + 1;
          } while (uVar14 < *(ulong *)(((unsigned char *)self) + 0x210));
        }
      }
      if (*(long *)(lVar6 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_ss_SsEffectEmitter_precalculate2(0x311b4cUL, (void *)static_cast<void (*)(SsEffectEmitter *)>(&ss_SsEffectEmitter_precalculate2));
