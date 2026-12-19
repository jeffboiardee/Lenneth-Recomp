#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_pCAL @ 0x96a960

void lift_c_png_handle_pCAL(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_handle_pCAL");
void lift_c_png_handle_pCAL(long param_1,long param_2,uint param_3)

{
  char *pcVar1;
  char *pcVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  ulong uVar13;
  char *pcVar14;
  char *pcVar15;
  ulong uVar16;
  char *pcVar17;
  uint uVar18;
  
  uVar13 = (ulong)param_3;
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) >> 2 & 1) != 0) {
    png_crc_finish(param_1,uVar13);
    pcVar15 = (char *)("out of place");
    goto LAB_0096aa98;
  }
  if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 10 & 1) != 0)) {
    png_crc_finish(param_1,uVar13);
    pcVar15 = (char *)("duplicate");
    goto LAB_0096aa98;
  }
  pcVar15 = (char *)(*(char **)(param_1 + 0x4d0));
  uVar16 = (ulong)(param_3 + 1);
  if (pcVar15 == (char *)0x0) {
LAB_0096aad0:
    pcVar15 = (char *)png_malloc_base(param_1,uVar16);
    if (pcVar15 != (char *)0x0) {
      *(char **)(param_1 + 0x4d0) = pcVar15;
      *(ulong *)(param_1 + 0x4d8) = uVar16;
      goto LAB_0096a9bc;
    }
    png_crc_finish(param_1,param_3);
  }
  else {
    if (*(ulong *)(param_1 + 0x4d8) < uVar16) {
      *(undefined8 *)(param_1 + 0x4d0) = 0;
      *(undefined8 *)(param_1 + 0x4d8) = 0;
      png_free(param_1,pcVar15);
      goto LAB_0096aad0;
    }
LAB_0096a9bc:
    png_crc_read(param_1,pcVar15,uVar13);
    iVar10 = png_crc_finish(param_1,0);
    if (iVar10 != 0) {
      return;
    }
    pcVar15[uVar13] = '\0';
    pcVar2 = (char *)(pcVar15 + uVar13);
    cVar3 = *pcVar15;
    pcVar14 = (char *)(pcVar15);
    while (cVar3 != '\0') {
      pcVar14 = (char *)(pcVar14 + 1);
      cVar3 = *pcVar14;
    }
    if (pcVar2 <= pcVar14 + 0xc) {
      pcVar15 = (char *)("invalid");
      goto LAB_0096aa98;
    }
    bVar4 = pcVar14[1];
    if ((char)bVar4 < '\0') {
      iVar10 = (uint)(byte)pcVar14[2] * 0x10000 + (uint)bVar4 * 0x1000000 + (uint)(byte)pcVar14[4] +
               (uint)(byte)pcVar14[3] * 0x100;
    }
    else {
      iVar10 = (uint)(byte)pcVar14[2] * 0x10000 + (uint)bVar4 * 0x1000000 + (uint)(byte)pcVar14[4] +
               (uint)(byte)pcVar14[3] * 0x100;
    }
    bVar4 = pcVar14[5];
    bVar5 = pcVar14[6];
    bVar6 = pcVar14[10];
    bVar7 = pcVar14[8];
    bVar8 = pcVar14[7];
    bVar9 = pcVar14[9];
    if ((((bVar6 != 2) && (bVar9 == 0)) || ((byte)(bVar9 - 1) < 2 && bVar6 != 3)) ||
       ((uVar18 = (uint)(ulong)bVar6, uVar18 != 4 && (bVar9 == 3)))) {
      pcVar15 = (char *)("invalid parameter count");
      goto LAB_0096aa98;
    }
    if (3 < bVar9) {
      png_chunk_benign_error(param_1,"unrecognized equation type");
    }
    cVar3 = pcVar14[0xb];
    pcVar17 = (char *)(pcVar14 + 0xb);
    while (cVar3 != '\0') {
      pcVar17 = (char *)(pcVar17 + 1);
      cVar3 = *pcVar17;
    }
    lVar11 = (decltype(lVar11))png_malloc_warn(param_1,(ulong)bVar6 << 3);
    if (lVar11 != 0) {
      lVar12 = 0;
      if (uVar18 != 0) {
        do {
          pcVar1 = (char *)(pcVar17 + 1);
          *(char **)(lVar11 + lVar12 * 8) = pcVar1;
          if (pcVar2 < pcVar1) {
LAB_0096ab9c:
            png_free(param_1,lVar11);
            pcVar15 = (char *)("invalid data");
            goto LAB_0096aa98;
          }
          cVar3 = pcVar17[1];
          pcVar17 = (char *)(pcVar1);
          while (cVar3 != '\0') {
            pcVar17 = (char *)(pcVar17 + 1);
            if (pcVar17 == pcVar2 + 1) goto LAB_0096ab9c;
            cVar3 = *pcVar17;
          }
          lVar12 = lVar12 + 1;
        } while ((int)lVar12 < (int)uVar18);
      }
      png_set_pCAL(param_1,param_2,pcVar15,iVar10,
                   (uint)bVar5 * 0x10000 + (uint)bVar4 * 0x1000000 + (uint)bVar7 +
                   (uint)bVar8 * 0x100,bVar9,(ulong)bVar6,pcVar14 + 0xb,lVar11);
      png_free(param_1,lVar11);
      return;
    }
  }
  pcVar15 = (char *)("out of memory");
LAB_0096aa98:
  png_chunk_benign_error(param_1,pcVar15);
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_pCAL_86a960(0x86a960UL, (void *)static_cast<void (*)(long, long, uint)>(&lift_c_png_handle_pCAL));
