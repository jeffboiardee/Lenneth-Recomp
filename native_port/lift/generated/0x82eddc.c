#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithPngData @ 0x82eddc

/* cocos2d_Image_initWithPngData(unsigned char const*, long) */

undefined8 __thiscall cocos2d_Image_initWithPngData(Image *self,uchar *param_1,long param_2)

{
  uint uVar1;
  byte *pbVar2;
  undefined8 *puVar3;
  long *plVar4;
  uint uVar5;
  long lVar6;
  byte bVar7;
  char cVar8;
  int iVar9;
  undefined4 uVar10;
  uint uVar11;
  jmp_buf *__env;
  void *__ptr;
  long lVar12;
  void *pvVar13;
  ulong uVar14;
  ulong uVar15;
  long lVar16;
  long lVar17;
  undefined8 uVar18;
  int iVar20;
  ulong uVar19;
  ulong uVar21;
  ulong uVar22;
  uchar *local_78;
  long lStack_70;
  undefined4 local_68;
  long local_60;
  long local_58;
  undefined8 local_50;
  long local_48;
  
  lVar6 = tpidr_el0;
  local_48 = *(long *)(lVar6 + 0x28);
  local_58 = 0;
  local_50 = 0;
  local_60 = 0;
  if (param_2 < 8) {
LAB_0082ee10:
    uVar18 = 0;
    goto LAB_0082ee68;
  }
  local_50 = *(undefined8 *)param_1;
  iVar9 = png_sig_cmp(&local_50,0,8);
  if (iVar9 != 0) goto LAB_0082ee40;
  local_58 = png_create_read_struct(&DAT_00a43bb0,0,0,0);
  if (local_58 == 0) goto LAB_0082ee10;
  local_60 = png_create_info_struct();
  if (local_60 == 0) {
LAB_0082ee40:
    uVar18 = 0;
  }
  else {
    __env = (jmp_buf *)png_set_longjmp_fn(local_58,lift_load(&PTR_longjmp_00bc0c80, 0, 8),0x100);
    iVar9 = setjmp(*__env);
    if (iVar9 != 0) goto LAB_0082ee40;
    local_68 = 0;
    local_78 = (uchar *)(param_1);
    lStack_70 = param_2;
    png_set_read_fn(local_58,&local_78,lift_code_addr(LAB_0082ff84));
    png_read_info(local_58,local_60);
    uVar10 = (decltype(uVar10))png_get_image_width(local_58,local_60);
    *(undefined4 *)(((unsigned char *)self) + 0x20) = uVar10;
    uVar10 = (decltype(uVar10))png_get_image_height(local_58,local_60);
    *(undefined4 *)(((unsigned char *)self) + 0x24) = uVar10;
    bVar7 = png_get_bit_depth(local_58,local_60);
    cVar8 = png_get_color_type(local_58,local_60);
    if (cVar8 == '\0') {
      if (bVar7 < 8) {
        png_set_expand_gray_1_2_4_to_8(local_58);
        bVar7 = 8;
      }
    }
    else if (cVar8 == '\x03') {
      png_set_palette_to_rgb(local_58);
    }
    iVar9 = png_get_valid(local_58,local_60,0x10);
    if (iVar9 != 0) {
      png_set_tRNS_to_alpha(local_58);
    }
    if (bVar7 == 0x10) {
      png_set_strip_16(local_58);
    }
    else if (bVar7 < 8) {
      png_set_packing(local_58);
    }
    png_read_update_info(local_58,local_60);
    png_get_bit_depth(local_58,local_60);
    uVar11 = (decltype(uVar11))png_get_color_type(local_58,local_60);
    if (((uVar11 & 0xff) < 7) && ((0x55U >> (ulong)(uVar11 & 0x1f) & 1) != 0)) {
      *(undefined4 *)(((unsigned char *)self) + 0x30) = *(undefined4 *)(&DAT_00a43be8 + (long)(char)uVar11 * 4);
    }
    __ptr = malloc((long)*(int *)(((unsigned char *)self) + 0x24) << 3);
    lVar12 = (decltype(lVar12))png_get_rowbytes(local_58,local_60);
    uVar5 = *(uint *)(((unsigned char *)self) + 0x24);
    *(long *)(((unsigned char *)self) + 0x18) = lVar12 * (int)uVar5;
    pvVar13 = malloc(lVar12 * (int)uVar5);
    *(void **)(((unsigned char *)self) + 0x10) = pvVar13;
    if (pvVar13 == (void *)0x0) {
      if (__ptr != (void *)0x0) {
        free(__ptr);
      }
      goto LAB_0082ee40;
    }
    if (0 < (int)uVar5) {
      if (uVar5 < 4) {
        uVar14 = 0;
      }
      else {
        uVar14 = 0;
        if (((~(uVar5 - 1) & 0xffff) != 0) && (uVar5 - 1 >> 0x10 == 0)) {
          uVar14 = (ulong)(uVar5 & 0xfffffffc);
          uVar15 = uVar14;
          uVar19 = (decltype(uVar19))lift_load(&DAT_009c73a8, 0, 8);
          do {
            iVar9 = (int)uVar19;
            iVar20 = (int)(uVar19 >> 0x20);
            uVar21 = uVar19 & 0xffff0000ffff;
            uVar22 = uVar19 & 0xffff;
            uVar1 = (int)uVar15 - 4;
            uVar15 = (ulong)uVar1;
            puVar3 = (undefined8 *)((long)__ptr + uVar22 * 8);
            uVar19 = (decltype(uVar19))CONCAT44(iVar20 + 4,iVar9 + 4);
            puVar3[1] = (undefined8)((void *)((long)pvVar13 + lVar12 * (uVar21 >> 0x20)));
            *puVar3 = (undefined8)((void *)((long)pvVar13 + lVar12 * uVar22));
            puVar3[3] = (undefined8)((void *)((long)pvVar13 + lVar12 * ((ulong)(iVar20 + 2) & 0xffff)));
            puVar3[2] = (undefined8)((void *)((long)pvVar13 + lVar12 * ((ulong)(iVar9 + 2) & 0xffff)));
          } while (uVar1 != 0);
          if (uVar5 == (uVar5 & 0xfffffffc)) goto LAB_0082f050;
        }
      }
      do {
        uVar15 = uVar14 & 0xffff;
        uVar1 = (int)uVar14 + 1;
        uVar14 = (ulong)uVar1;
        *(void **)((long)__ptr + uVar15 * 8) = (void *)((long)pvVar13 + lVar12 * uVar15);
      } while ((int)(uVar1 & 0xffff) < (int)uVar5);
    }
LAB_0082f050:
    png_read_image(local_58,__ptr);
    png_read_end(local_58,0);
    if (((uVar11 & 0xff) == 6) && (LIFT_DATA_PTR_BYTE(0xac5550) != '\0')) {
      if (0 < *(int *)(((unsigned char *)self) + 0x24) * *(int *)(((unsigned char *)self) + 0x20)) {
        lVar16 = *(long *)(((unsigned char *)self) + 0x10);
        uVar14 = 0;
        lVar12 = 1;
        lVar17 = lVar16;
        while( true ) {
          pbVar2 = (byte *)(lVar17 + (uVar14 & 0xfffffffc));
          iVar9 = pbVar2[3] + 1;
          *(uint *)(lVar16 + uVar14) =
               iVar9 * (uint)pbVar2[1] & 0x1ff00 | (uint)pbVar2[3] << 0x18 |
               iVar9 * (uint)*pbVar2 >> 8 | iVar9 * (uint)pbVar2[2] * 0x100 & 0x1ff0000;
          if ((long)*(int *)(((unsigned char *)self) + 0x24) * (long)*(int *)(((unsigned char *)self) + 0x20) <= lVar12) break;
          lVar17 = *(long *)(((unsigned char *)self) + 0x10);
          lVar12 = lVar12 + 1;
          uVar14 = uVar14 + 4;
        }
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x13c) = 0x1;
    }
    if (__ptr != (void *)0x0) {
      free(__ptr);
    }
    uVar18 = 1;
  }
  if (local_58 != 0) {
    plVar4 = (long *)0x0;
    if (local_60 != 0) {
      plVar4 = (long *)(&local_60);
    }
    png_destroy_read_struct(&local_58,plVar4,0);
  }
LAB_0082ee68:
  if (*(long *)(lVar6 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar18;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithPngData(0x72eddcUL, (void *)static_cast<undefined8 (*)(Image *, uchar *, long)>(&cocos2d_Image_initWithPngData));
