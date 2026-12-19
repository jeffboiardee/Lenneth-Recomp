#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sPLT @ 0x969e34

void lift_c_png_handle_sPLT(long param_1,undefined8 param_2,uint param_3) LIFT_C_LABEL("png_handle_sPLT");
void lift_c_png_handle_sPLT(long param_1,undefined8 param_2,uint param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  ushort *puVar4;
  ulong uVar5;
  char *pcVar6;
  byte *pbVar7;
  char *pcVar8;
  char *local_20;
  char local_18;
  ushort *local_10;
  uint local_8;
  
  iVar2 = *(int *)(param_1 + 0x49c);
  if (iVar2 != 0) {
    if (iVar2 == 1) {
LAB_0096a034:
      png_crc_finish(param_1,param_3);
      return;
    }
    *(int *)(param_1 + 0x49c) = iVar2 + -1;
    if (iVar2 + -1 == 1) {
      png_warning(param_1,"No space in chunk cache for sPLT");
      goto LAB_0096a034;
    }
  }
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) >> 2 & 1) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  pcVar8 = (char *)(*(char **)(param_1 + 0x4d0));
  uVar5 = (ulong)(param_3 + 1);
  if (pcVar8 != (char *)0x0) {
    if (uVar5 <= *(ulong *)(param_1 + 0x4d8)) goto LAB_00969e98;
    *(undefined8 *)(param_1 + 0x4d0) = 0;
    *(undefined8 *)(param_1 + 0x4d8) = 0;
    png_free(param_1,pcVar8);
  }
  pcVar8 = (char *)png_malloc_base(param_1,uVar5);
  if (pcVar8 == (char *)0x0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of memory");
    return;
  }
  *(char **)(param_1 + 0x4d0) = pcVar8;
  *(ulong *)(param_1 + 0x4d8) = uVar5;
LAB_00969e98:
  png_crc_read(param_1,pcVar8,param_3);
  iVar2 = png_crc_finish(param_1,0);
  if (iVar2 == 0) {
    pcVar8[param_3] = '\0';
    cVar1 = *pcVar8;
    pcVar6 = (char *)(pcVar8);
    while (cVar1 != '\0') {
      pcVar6 = (char *)(pcVar6 + 1);
      cVar1 = *pcVar6;
    }
    if (pcVar8 + ((ulong)param_3 - 2) < pcVar6 + 1) {
      png_warning(param_1,"malformed sPLT chunk");
    }
    else {
      local_18 = pcVar6[1];
      pbVar7 = (byte *)(pcVar6 + 2);
      uVar3 = 6;
      if (local_18 != '\b') {
        uVar3 = 10;
      }
      param_3 = param_3 - ((int)(intptr_t)pbVar7 - (int)(intptr_t)pcVar8);
      local_8 = 0;
      if (uVar3 != 0) {
        local_8 = param_3 / uVar3;
      }
      if (param_3 == local_8 * uVar3) {
        local_10 = (ushort *)png_malloc_warn(param_1,(ulong)local_8 * 10);
        if (local_10 == (ushort *)0x0) {
          png_warning(param_1,"sPLT chunk requires too much memory");
        }
        else {
          if (0 < (int)local_8) {
            iVar2 = 0;
            puVar4 = (ushort *)(local_10);
            if (local_18 == '\b') {
              do {
                *puVar4 = (ushort)*pbVar7;
                iVar2 = iVar2 + 1;
                puVar4[1] = (ushort)pbVar7[1];
                puVar4[2] = (ushort)pbVar7[2];
                puVar4[3] = (ushort)pbVar7[3];
                puVar4[4] = CONCAT11(pbVar7[4],pbVar7[5]);
                puVar4 = (ushort *)(puVar4 + 5);
                pbVar7 = (byte *)(pbVar7 + 6);
              } while (iVar2 < (int)local_8);
            }
            else {
              do {
                iVar2 = iVar2 + 1;
                *puVar4 = CONCAT11(*pbVar7,pbVar7[1]);
                puVar4[1] = CONCAT11(pbVar7[2],pbVar7[3]);
                puVar4[2] = CONCAT11(pbVar7[4],pbVar7[5]);
                puVar4[3] = CONCAT11(pbVar7[6],pbVar7[7]);
                puVar4[4] = CONCAT11(pbVar7[8],pbVar7[9]);
                puVar4 = (ushort *)(puVar4 + 5);
                pbVar7 = (byte *)(pbVar7 + 10);
              } while (iVar2 < (int)local_8);
            }
          }
          local_20 = (char *)(pcVar8);
          png_set_sPLT(param_1,param_2,&local_20,1);
          png_free(param_1,local_10);
        }
      }
      else {
        png_warning(param_1,"sPLT chunk has bad length");
      }
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_sPLT_869e34(0x869e34UL, (void *)static_cast<void (*)(long, undefined8, uint)>(&lift_c_png_handle_sPLT));
