#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00843848 @ 0x843848

void FUN_00843848(lift_string
                  *param_1,long param_2) LIFT_C_LABEL("FUN_00843848");
void FUN_00843848(lift_string
                  *param_1,long param_2)

{
  ulong uVar1;
  char *pcVar2;
  lift_string bVar3;
  
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  switch(*(undefined4 *)(param_2 + 0xc)) {
  case 1:
    if (param_1 !=
        (lift_string *)lift_load(&PTR_LISTENER_ID_00bc3fc8, 0, 8)) {
      uVar1 = *(ulong *)((*(unsigned char **)&PTR_LISTENER_ID_00bc3fc8) + 8);
      pcVar2 = (char *)(*(char **)((*(unsigned char **)&PTR_LISTENER_ID_00bc3fc8) + 0x10));
      if ((*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc3fc8, 0, 8) & 1) == 0) {
        pcVar2 = (*(unsigned char **)&PTR_LISTENER_ID_00bc3fc8) + 1;
        uVar1 = (ulong)((byte)*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc3fc8, 0, 8) >> 1);
      }
                    /* try { // try from 008438b0 to 00843987 has its CatchHandler @ 008439c8 */
      lift_string_assign(param_1,pcVar2,uVar1);
    }
    break;
  case 2:
    if (param_1 !=
        (lift_string *)lift_load(&PTR_LISTENER_ID_00bc5c80, 0, 8)) {
      uVar1 = *(ulong *)((*(unsigned char **)&PTR_LISTENER_ID_00bc5c80) + 8);
      pcVar2 = (char *)(*(char **)((*(unsigned char **)&PTR_LISTENER_ID_00bc5c80) + 0x10));
      if ((*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc5c80, 0, 8) & 1) == 0) {
        pcVar2 = (*(unsigned char **)&PTR_LISTENER_ID_00bc5c80) + 1;
        uVar1 = (ulong)((byte)*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc5c80, 0, 8) >> 1);
      }
      lift_string_assign(param_1,pcVar2,uVar1);
    }
    break;
  case 3:
    if (param_1 !=
        (lift_string *)lift_load(&PTR_LISTENER_ID_00bbfe38, 0, 8)) {
      uVar1 = *(ulong *)((*(unsigned char **)&PTR_LISTENER_ID_00bbfe38) + 8);
      pcVar2 = (char *)(*(char **)((*(unsigned char **)&PTR_LISTENER_ID_00bbfe38) + 0x10));
      if ((*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bbfe38, 0, 8) & 1) == 0) {
        pcVar2 = (*(unsigned char **)&PTR_LISTENER_ID_00bbfe38) + 1;
        uVar1 = (ulong)((byte)*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bbfe38, 0, 8) >> 1);
      }
      lift_string_assign(param_1,pcVar2,uVar1);
    }
    break;
  case 4:
    if (param_1 !=
        (lift_string *)lift_load(&PTR_LISTENER_ID_00bc5758, 0, 8)) {
      uVar1 = *(ulong *)((*(unsigned char **)&PTR_LISTENER_ID_00bc5758) + 8);
      pcVar2 = (char *)(*(char **)((*(unsigned char **)&PTR_LISTENER_ID_00bc5758) + 0x10));
      if ((*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc5758, 0, 8) & 1) == 0) {
        pcVar2 = (*(unsigned char **)&PTR_LISTENER_ID_00bc5758) + 1;
        uVar1 = (ulong)((byte)*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc5758, 0, 8) >> 1);
      }
      lift_string_assign(param_1,pcVar2,uVar1);
    }
    break;
  case 5:
    if (param_1 !=
        (lift_string *)lift_load(&PTR_LISTENER_ID_00bc4c18, 0, 8)) {
      uVar1 = *(ulong *)((*(unsigned char **)&PTR_LISTENER_ID_00bc4c18) + 8);
      pcVar2 = (char *)(*(char **)((*(unsigned char **)&PTR_LISTENER_ID_00bc4c18) + 0x10));
      if ((*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc4c18, 0, 8) & 1) == 0) {
        pcVar2 = (*(unsigned char **)&PTR_LISTENER_ID_00bc4c18) + 1;
        uVar1 = (ulong)((byte)*(unsigned char *)lift_load(&PTR_LISTENER_ID_00bc4c18, 0, 8) >> 1);
      }
      lift_string_assign(param_1,pcVar2,uVar1);
    }
    break;
  case 6:
    if ((lift_string *)
        (param_2 + 0x28) != param_1) {
      bVar3 = *(lift_string *)
               (param_2 + 0x28);
      uVar1 = *(ulong *)(param_2 + 0x30);
      pcVar2 = (char *)(*(char **)(param_2 + 0x38));
      if (((*(byte *)&bVar3) & 1) == 0) {
        pcVar2 = (char *)(param_2 + 0x29);
        uVar1 = (ulong)((*(byte *)&bVar3) >> 1);
      }
                    /* try { // try from 008439b0 to 008439b7 has its CatchHandler @ 008439c4 */
      lift_string_assign(param_1,pcVar2,uVar1);
    }
  }
  return;
}


static lift_fn_register lift_reg_FUN_00843848(0x743848UL, (void *)static_cast<void (*)(lift_string
                  *, long)>(&FUN_00843848));
