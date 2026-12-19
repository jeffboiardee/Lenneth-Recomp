#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row_up_neon @ 0x97b010

void png_read_filter_row_up_neon(long param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  
  puVar1 = (undefined8 *)((long)param_2 + *(long *)(param_1 + 8));
  for (; param_2 < (void *)puVar1; param_2 = param_2 + 2) {
    uVar3 = param_2[1];
    uVar2 = *param_2;
    uVar5 = param_3[1];
    uVar4 = *param_3;
    param_2[1] = CONCAT17((char)((ulong)uVar3 >> 0x38) + (char)((ulong)uVar5 >> 0x38),
                          CONCAT16((char)((ulong)uVar3 >> 0x30) + (char)((ulong)uVar5 >> 0x30),
                                   CONCAT15((char)((ulong)uVar3 >> 0x28) +
                                            (char)((ulong)uVar5 >> 0x28),
                                            CONCAT14((char)((ulong)uVar3 >> 0x20) +
                                                     (char)((ulong)uVar5 >> 0x20),
                                                     CONCAT13((char)((ulong)uVar3 >> 0x18) +
                                                              (char)((ulong)uVar5 >> 0x18),
                                                              CONCAT12((char)((ulong)uVar3 >> 0x10)
                                                                       + (char)((ulong)uVar5 >> 0x10
                                                                               ),
                                                                       CONCAT11((char)((ulong)uVar3
                                                                                      >> 8) +
                                                                                (char)((ulong)uVar5
                                                                                      >> 8),
                                                                                (char)uVar3 +
                                                                                (char)uVar5)))))));
    *param_2 = CONCAT17((char)((ulong)uVar2 >> 0x38) + (char)((ulong)uVar4 >> 0x38),
                        CONCAT16((char)((ulong)uVar2 >> 0x30) + (char)((ulong)uVar4 >> 0x30),
                                 CONCAT15((char)((ulong)uVar2 >> 0x28) +
                                          (char)((ulong)uVar4 >> 0x28),
                                          CONCAT14((char)((ulong)uVar2 >> 0x20) +
                                                   (char)((ulong)uVar4 >> 0x20),
                                                   CONCAT13((char)((ulong)uVar2 >> 0x18) +
                                                            (char)((ulong)uVar4 >> 0x18),
                                                            CONCAT12((char)((ulong)uVar2 >> 0x10) +
                                                                     (char)((ulong)uVar4 >> 0x10),
                                                                     CONCAT11((char)((ulong)uVar2 >>
                                                                                    8) +
                                                                              (char)((ulong)uVar4 >>
                                                                                    8),(char)uVar2 +
                                                                                       (char)uVar4))
                                                           )))));
    param_3 = param_3 + 2;
  }
  return;
}


static lift_fn_register lift_reg_png_read_filter_row_up_neon(0x87b010UL, (void *)static_cast<void (*)(long, undefined8 *, undefined8 *)>(&png_read_filter_row_up_neon));
