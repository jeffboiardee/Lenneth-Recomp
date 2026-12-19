#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_tEXt @ 0x96b060

void lift_c_png_handle_tEXt(long param_1,undefined8 param_2,uint param_3) LIFT_C_LABEL("png_handle_tEXt");
void lift_c_png_handle_tEXt(long param_1,undefined8 param_2,uint param_3)

{
  uint uVar1;
  ulong uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  ulong uVar6;
  undefined4 local_38 [2];
  char *local_30;
  char *local_28;
  size_t local_20;
  undefined8 local_18;
  undefined8 local_10;
  undefined8 local_8;
  
  iVar3 = *(int *)(param_1 + 0x49c);
  uVar6 = (ulong)param_3;
  if (iVar3 != 0) {
    if (iVar3 == 1) {
      png_crc_finish(param_1,uVar6);
      return;
    }
    *(int *)(param_1 + 0x49c) = iVar3 + -1;
    if (iVar3 + -1 == 1) {
      png_crc_finish(param_1,uVar6);
      png_chunk_benign_error(param_1,"no space in chunk cache");
      return;
    }
  }
  uVar1 = *(uint *)(param_1 + 0x164);
  if ((uVar1 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((uVar1 >> 2 & 1) == 0) {
    pcVar5 = (char *)(*(char **)(param_1 + 0x4d0));
  }
  else {
    pcVar5 = (char *)(*(char **)(param_1 + 0x4d0));
    *(uint *)(param_1 + 0x164) = uVar1 | 8;
  }
  uVar2 = (ulong)(param_3 + 1);
  if (pcVar5 != (char *)0x0) {
    if (uVar2 <= *(ulong *)(param_1 + 0x4d8)) goto LAB_0096b0c4;
    *(undefined8 *)(param_1 + 0x4d0) = 0;
    *(undefined8 *)(param_1 + 0x4d8) = 0;
    png_free(param_1,pcVar5);
  }
  pcVar5 = (char *)png_malloc_base(param_1,uVar2);
  if (pcVar5 == (char *)0x0) {
    png_chunk_warning(param_1,"insufficient memory to read chunk");
    png_chunk_benign_error(param_1,"out of memory");
    return;
  }
  *(char **)(param_1 + 0x4d0) = pcVar5;
  *(ulong *)(param_1 + 0x4d8) = uVar2;
LAB_0096b0c4:
  png_crc_read(param_1,pcVar5,uVar6);
  iVar3 = png_crc_finish(param_1,0);
  if (iVar3 == 0) {
    pcVar5[uVar6] = '\0';
    local_28 = (char *)(pcVar5 + uVar6);
    pcVar4 = (char *)(pcVar5);
    if (*pcVar5 != '\0') {
      do {
        pcVar4 = (char *)(pcVar4 + 1);
      } while (*pcVar4 != '\0');
    }
    if (pcVar4 != local_28) {
      local_28 = (char *)(pcVar4 + 1);
    }
    local_38[0] = 0xffffffff;
    local_10 = 0;
    local_8 = 0;
    local_18 = 0;
    local_30 = (char *)(pcVar5);
    local_20 = strlen(local_28);
    iVar3 = png_set_text_2(param_1,param_2,local_38,1);
    if (iVar3 != 0) {
      png_warning(param_1,"Insufficient memory to process text chunk");
      return;
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_tEXt_86b060(0x86b060UL, (void *)static_cast<void (*)(long, undefined8, uint)>(&lift_c_png_handle_tEXt));
