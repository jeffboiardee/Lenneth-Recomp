// NOTE: hand-fixed: 1 virtual call(s) had dropped the receiver; it is passed again.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Update @ 0x427354

/* CMenuManager_Update(int) */

void __thiscall CMenuManager_Update(CMenuManager *self,int param_1)

{
  CMenuManager *pCVar1;
  long lVar2;
  long *plVar3;
  void *pvVar4;
  Lib_CRISoundManager *pLVar5;
  ulong uVar6;
    alignas(8) unsigned char frame_128[0x18];
    alignas(8) unsigned char frame_110[0x18];
    alignas(8) unsigned char frame_f8[0x18];
    alignas(8) unsigned char frame_e0[0x18];
    alignas(8) unsigned char frame_c8[0x18];
    alignas(8) unsigned char frame_b0[0x18];
    alignas(8) unsigned char frame_98[0x18];
  long local_80;
  
  lVar2 = tpidr_el0;
  local_80 = *(long *)(lVar2 + 0x28);
  if (*(long **)self != (long *)0x0) {
    lift_icall((void *)(**(long **)((unsigned char *)self) + 0x18), *(long **)((unsigned char *)self));
    plVar3 = (long *)(*(long **)self);
    if ((1.0 <= *(float *)(plVar3 + 10)) && (2 < *(int *)((long)plVar3 + 0x5c))) {
      lift_icall((void *)(*plVar3 + 8), (void *)plVar3);
      *(undefined8 *)self = 0;
    }
  }
  if (*(long **)(((unsigned char *)self) + 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 8) + 0x18), *(long **)(((unsigned char *)self) + 8));
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 8));
    if ((1.0 <= *(float *)(plVar3 + 10)) && (2 < *(int *)((long)plVar3 + 0x5c))) {
      lift_icall((void *)(*plVar3 + 8), (void *)plVar3);
      *(undefined8 *)(((unsigned char *)self) + 8) = 0;
    }
  }
  if (*(long **)(((unsigned char *)self) + 0x10) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0x18), *(long **)(((unsigned char *)self) + 0x10));
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
    if ((1.0 <= *(float *)(plVar3 + 10)) && (2 < *(int *)((long)plVar3 + 0x5c))) {
      lift_icall((void *)(*plVar3 + 8), (void *)plVar3);
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
    }
  }
  if (*(long **)(((unsigned char *)self) + 0x18) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0x18), *(long **)(((unsigned char *)self) + 0x18));
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
    if ((1.0 <= *(float *)(plVar3 + 10)) && (2 < *(int *)((long)plVar3 + 0x5c))) {
      lift_icall((void *)(*plVar3 + 8), (void *)plVar3);
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
    }
  }
  pCVar1 = (CMenuManager *)(((unsigned char *)self) + 0x38);
  *(int *)(((unsigned char *)self) + 0x24) = *(int *)(((unsigned char *)self) + 0x24) + 1;
  *(int *)(((unsigned char *)self) + 0x28) = *(int *)(((unsigned char *)self) + 0x28) + param_1;
  uVar6 = 0;
  if (*(int *)pCVar1 != 0) goto LAB_00427500;
switchD_00427518_default:
  do {
    *(undefined4 *)(((unsigned char *)pCVar1) + uVar6 * 4) = 0;
    uVar6 = uVar6 + 1;
    if (uVar6 == 7) {
      if (*(long *)(lVar2 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while (*(int *)(((unsigned char *)pCVar1) + uVar6 * 4) == 0);
LAB_00427500:
  switch(uVar6 & 0xffffffff) {
  case 0:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_98),"winData/SE003_hca.hca");
                    /* try { // try from 00427534 to 0042754b has its CatchHandler @ 00427778 */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,3,((lift_string *)frame_98),0x7f40,0x14a1);
    if (((byte)((unsigned char *)frame_98)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_98 + 0x10)));
    break;
  case 1:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_b0),"winData/SE004_hca.hca");
                    /* try { // try from 00427624 to 0042763b has its CatchHandler @ 00427728 */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,3,((lift_string *)frame_b0),0x7f40,0x209);
    if (((byte)((unsigned char *)frame_b0)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_b0 + 0x10)));
    break;
  case 2:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_c8),"winData/SE001_hca.hca");
                    /* try { // try from 004275ac to 004275c3 has its CatchHandler @ 00427750 */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,3,((lift_string *)frame_c8),0x7f40,0x2b3);
    if (((byte)((unsigned char *)frame_c8)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_c8 + 0x10)));
    break;
  case 3:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_110),"winData/SE007_hca.hca");
                    /* try { // try from 004275e8 to 004275ff has its CatchHandler @ 0042773c */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,3,((lift_string *)frame_110),0x7f40,0x1f96);
    if (((byte)((unsigned char *)frame_110)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_110 + 0x10)));
    break;
  case 4:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_e0),"winData/SE007_hca.hca");
                    /* try { // try from 00427570 to 00427587 has its CatchHandler @ 00427764 */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,3,((lift_string *)frame_e0),0x7f40,0x1f96);
    if (((byte)((unsigned char *)frame_e0)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_e0 + 0x10)));
    break;
  case 5:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_f8),"winData/SE005_hca.hca");
                    /* try { // try from 00427660 to 00427677 has its CatchHandler @ 00427714 */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,3,((lift_string *)frame_f8),0x7f40,0x407);
    if (((byte)((unsigned char *)frame_f8)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_f8 + 0x10)));
    break;
  case 6:
    pLVar5 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    lift_string_lift_string(((lift_string *)frame_128),"winData/gamestart_hca.hca");
                    /* try { // try from 0042769c to 004276b7 has its CatchHandler @ 00427700 */
    fine_lib_Lib_CRISoundManager_set_reservation_sound_data(pLVar5,4,((lift_string *)frame_128),0x7f40,0x11570);
    if (((byte)((unsigned char *)frame_128)[0] & 1) == 0) goto switchD_00427518_default;
    pvVar4 = (*((void **)((char *)frame_128 + 0x10)));
    break;
  default:
    goto switchD_00427518_default;
  }
  lift_delete(pvVar4);
  goto switchD_00427518_default;
}


static lift_fn_register lift_reg_CMenuManager_Update(0x327354UL, (void *)static_cast<void (*)(CMenuManager *, int)>(&CMenuManager_Update));
