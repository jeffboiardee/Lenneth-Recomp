#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithJpgData @ 0x82f1f8

/* cocos2d_Image_initWithJpgData(unsigned char const*, long) */

undefined8 cocos2d_Image_initWithJpgData(uchar *param_1,long param_2)

{
  long lVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ulong __size;
  void *pvVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  int iVar9;
  long lVar10;
  void *local_4a0;
  undefined1 *local_498 [21];
  jmp_buf _Stack_3f0;
  undefined8 local_2f0 [7];
  int local_2b4;
  undefined4 local_2b0;
  int local_268;
  uint local_264;
  int local_25c;
  uint local_248;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  local_4a0 = (void *)0x0;
  local_2f0[0] = jpeg_std_error(local_498);
  local_498[0] = lift_code_addr(LAB_0082ff58);
  iVar5 = setjmp(_Stack_3f0);
  if (iVar5 == 0) {
    jpeg_CreateDecompress(local_2f0,0x5a,0x298);
    jpeg_read_header(local_2f0,1);
    if (local_2b4 == 1) {
      uVar7 = 6;
    }
    else {
      local_2b0 = 2;
      uVar7 = 3;
    }
    *(undefined4 *)(param_1 + 0x30) = uVar7;
    jpeg_start_decompress(local_2f0);
    iVar9 = local_25c;
    uVar3 = local_264;
    iVar5 = local_268;
    *(int *)(param_1 + 0x20) = local_268;
    *(uint *)(param_1 + 0x24) = local_264;
    __size = (ulong)(local_264 * local_268 * local_25c);
    *(ulong *)(param_1 + 0x18) = __size;
    pvVar6 = malloc(__size);
    *(void **)(param_1 + 0x10) = pvVar6;
    if (pvVar6 == (void *)0x0) {
      uVar8 = 0;
      goto LAB_0082f25c;
    }
    if (local_248 < uVar3) {
      uVar8 = 1;
      local_4a0 = pvVar6;
      jpeg_read_scanlines(local_2f0,&local_4a0,1);
      if (local_248 < local_264) {
        lVar10 = 0;
        uVar8 = 1;
        do {
          iVar4 = local_25c;
          iVar2 = local_268;
          lVar10 = lVar10 + (ulong)(uint)(iVar9 * iVar5);
          local_4a0 = (void *)(*(long *)(param_1 + 0x10) + lVar10);
          jpeg_read_scanlines(local_2f0,&local_4a0,1);
          iVar5 = iVar2;
          iVar9 = iVar4;
        } while (local_248 < local_264);
      }
    }
    else {
      uVar8 = 1;
    }
  }
  else {
    uVar8 = 0;
  }
  jpeg_destroy_decompress(local_2f0);
LAB_0082f25c:
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar8;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithJpgData(0x72f1f8UL, (void *)static_cast<undefined8 (*)(uchar *, long)>(&cocos2d_Image_initWithJpgData));
