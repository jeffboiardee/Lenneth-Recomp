#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// tgaLoadBuffer @ 0x85c030

/* cocos2d_tgaLoadBuffer(unsigned char*, long) */

sImageTGA * cocos2d_tgaLoadBuffer(uchar *param_1,long param_2)

{
  undefined1 *puVar1;
  long lVar2;
  unsigned char sVar3;
  unsigned char sVar4;
  undefined1 uVar5;
  byte bVar6;
  short sVar7;
  short sVar8;
  long lVar9;
  byte bVar10;
  sImageTGA *psVar11;
  ulong uVar12;
  void *__dest;
  undefined4 uVar13;
  ulong uVar14;
  ulong uVar15;
  long lVar16;
  int iVar17;
  size_t __n;
  ulong uVar18;
  byte bVar19;
  undefined1 local_6c [2];
  undefined1 local_6a;
  long local_68;
  
  lVar9 = tpidr_el0;
  local_68 = *(long *)(lVar9 + 0x28);
  if (param_1 == (uchar *)0x0) {
    psVar11 = (sImageTGA *)0x0;
    goto LAB_0085c244;
  }
  psVar11 = (sImageTGA *)(malloc(0x20));
  uVar12 = (decltype(uVar12))cocos2d_tgaLoadHeader(param_1,param_2,psVar11);
  if ((uVar12 & 1) == 0) {
LAB_0085c23c:
    uVar13 = 4;
  }
  else {
    sVar3 = ((unsigned char *)psVar11)[4];
    if (((byte)sVar3 - 2 < 2) || ((byte)sVar3 == 10)) {
      sVar4 = ((unsigned char *)psVar11)[5];
      sVar7 = *(short *)(((unsigned char *)psVar11) + 8);
      sVar8 = *(short *)(((unsigned char *)psVar11) + 6);
      bVar10 = (byte)sVar4 >> 3;
      uVar12 = (ulong)bVar10;
      __dest = malloc((long)(int)((int)sVar7 * (uint)(ulong)bVar10 * (int)sVar8));
      *(void **)(((unsigned char *)psVar11) + 0x10) = __dest;
      if (__dest != (void *)0x0) {
        if (sVar3 == (unsigned char)0xa) {
          iVar17 = (int)sVar8 * (int)sVar7;
          if (iVar17 != 0) {
            uVar18 = 0;
            uVar14 = 0x12;
LAB_0085c14c:
            if (uVar14 + 1 <= (ulong)param_2) {
              bVar6 = param_1[uVar14];
              bVar19 = bVar6 & 0x7f;
              uVar15 = uVar14 + 1;
              while (uVar14 = uVar15 + uVar12, uVar14 <= (ulong)param_2) {
                __memcpy_chk(local_6c,param_1 + uVar15,uVar12,4);
                uVar5 = local_6c[0];
                if (0x17 < (byte)sVar4) {
                  local_6c[0] = local_6a;
                  local_6a = uVar5;
                }
                do {
                  memcpy((void *)(*(long *)(((unsigned char *)psVar11) + 0x10) + uVar18),local_6c,uVar12);
                  iVar17 = iVar17 + -1;
                  uVar18 = (ulong)((int)uVar18 + (uint)(ulong)bVar10);
                  if (iVar17 == 0) goto LAB_0085c220;
                  if (bVar19 == 0) goto LAB_0085c14c;
                  bVar19 = bVar19 - 1;
                  uVar15 = uVar14;
                } while ((bVar6 & 0x80) != 0);
              }
            }
          }
        }
        else {
          iVar17 = (uint)(ulong)bVar10 * (int)sVar7 * (int)sVar8;
          __n = (size_t)iVar17;
          if ((ulong)param_2 < __n + 0x12) {
            uVar13 = 2;
            goto LAB_0085c240;
          }
          memcpy(__dest,param_1 + 0x12,__n);
          if ((0x17 < (byte)sVar4) && (0 < iVar17)) {
            lVar16 = 0;
            do {
              puVar1 = (undefined1 *)(*(long *)(((unsigned char *)psVar11) + 0x10) + lVar16);
              uVar5 = *puVar1;
              *puVar1 = puVar1[2];
              lVar2 = *(long *)(((unsigned char *)psVar11) + 0x10) + lVar16;
              lVar16 = lVar16 + uVar12;
              *(undefined1 *)(lVar2 + 2) = uVar5;
            } while (lVar16 < (long)__n);
          }
        }
LAB_0085c220:
        *(undefined4 *)psVar11 = 0;
        if ((*(int *)(((unsigned char *)psVar11) + 0x18) == 0) ||
           (cocos2d_tgaFlipImage(psVar11), *(int *)(((unsigned char *)psVar11) + 0x18) == 0)) goto LAB_0085c244;
      }
      goto LAB_0085c23c;
    }
    if (sVar3 == (unsigned char)0x1) {
      uVar13 = 3;
    }
    else {
      uVar13 = 5;
    }
  }
LAB_0085c240:
  *(undefined4 *)psVar11 = uVar13;
LAB_0085c244:
  if (*(long *)(lVar9 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return psVar11;
}


static lift_fn_register lift_reg_cocos2d_tgaLoadBuffer(0x75c030UL, (void *)static_cast<sImageTGA * (*)(uchar *, long)>(&cocos2d_tgaLoadBuffer));
