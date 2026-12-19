#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_IHDR @ 0x968e14

void lift_c_png_handle_IHDR(long param_1,undefined8 param_2,int param_3) LIFT_C_LABEL("png_handle_IHDR");
void lift_c_png_handle_IHDR(long param_1,undefined8 param_2,int param_3)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  ulong uVar5;
  ulong uVar6;
  undefined1 auStack_18 [4];
  undefined1 auStack_14 [4];
  char local_10;
  char local_f;
  undefined1 local_e;
  undefined1 local_d;
  undefined1 local_c;
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if ((*(uint *)(param_1 + 0x164) & 1) != 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"out of place");
  }
  if (param_3 != 0xd) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"invalid");
  }
  *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 1;
  png_crc_read(param_1,auStack_18);
  png_crc_finish(param_1,0);
  uVar3 = (decltype(uVar3))png_get_uint_31(param_1,auStack_18);
  uVar6 = (ulong)uVar3;
  uVar4 = (decltype(uVar4))png_get_uint_31(param_1,auStack_14);
  *(undefined4 *)(param_1 + 0x234) = uVar4;
  *(uint *)(param_1 + 0x230) = uVar3;
  *(char *)(param_1 + 0x2b0) = local_10;
  *(undefined1 *)(param_1 + 0x2ac) = local_c;
  *(char *)(param_1 + 0x2af) = local_f;
  *(undefined1 *)(param_1 + 0x454) = local_d;
  *(undefined1 *)(param_1 + 0x490) = local_e;
  if (local_f == '\x04') {
    cVar2 = '\x02';
    *(undefined1 *)(param_1 + 0x2b3) = 2;
  }
  else {
    if (local_f == '\x06') {
      *(undefined1 *)(param_1 + 0x2b3) = 4;
      bVar1 = local_10 * '\x04';
      *(byte *)(param_1 + 0x2b2) = bVar1;
      goto joined_r0x00968f68;
    }
    if (local_f == '\x02') {
      cVar2 = '\x03';
      *(undefined1 *)(param_1 + 0x2b3) = 3;
    }
    else {
      cVar2 = '\x01';
      *(undefined1 *)(param_1 + 0x2b3) = 1;
    }
  }
  bVar1 = cVar2 * local_10;
  *(byte *)(param_1 + 0x2b2) = bVar1;
joined_r0x00968f68:
  if (bVar1 < 8) {
    uVar5 = uVar6 * bVar1 + 7 >> 3;
  }
  else {
    uVar5 = uVar6 * (bVar1 >> 3);
  }
  *(ulong *)(param_1 + 0x240) = uVar5;
  png_set_IHDR(param_1,param_2,uVar6,uVar4);
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_IHDR_868e14(0x868e14UL, (void *)static_cast<void (*)(long, undefined8, int)>(&lift_c_png_handle_IHDR));
