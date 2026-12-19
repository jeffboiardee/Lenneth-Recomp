#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// setPartsParentage @ 0x4066a4

/* ss_Player_setPartsParentage() */

void __thiscall ss_Player_setPartsParentage(Player *self)

{
  undefined *puVar1;
  ulong uVar2;
  long lVar3;
  undefined *puVar4;
  long *plVar5;
  Player *this_00;
  void **pp_Var6;
  time_t tVar7;
  long *plVar8;
  long lVar9;
  int *piVar10;
  long lVar11;
  long lVar12;
  long lVar13;
    alignas(8) unsigned char frame_a0[0x18];
    alignas(8) unsigned char frame_88[0x18];
  __tree_end_node *p_Stack_70;
  long local_68;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_seedMakeID_00bc25c8, 0, 8);
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  if ((*(long *)(((unsigned char *)self) + 0x518) != 0) &&
     (lVar11 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38), 0 < *(short *)(lVar11 + 0xc))) {
    lVar13 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc1378) + 0x10;
    lVar12 = 0;
    piVar10 = (int *)(*(int *)(lVar11 + 4) + lVar13 + 0x14);
    do {
      plVar8 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x520) + lVar12 * 8));
      if (lVar12 == 0) {
        plVar8[0xbb] = 0;
        plVar5 = (long *)plVar8[0xbc];
      }
      else {
        plVar8[0xbb] = *(long *)(*(long *)(((unsigned char *)self) + 0x520) +
                                (long)*(short *)((long)piVar10 + -0xe) * 8);
        plVar5 = (long *)plVar8[0xbc];
      }
      if (plVar5 != (long *)0x0) {
        lift_icall((void *)(*plVar5 + 0x268), plVar5,1);
        plVar8[0xbc] = 0;
      }
      lift_string_lift_string(((lift_string *)frame_88),(char *)(lVar13 + piVar10[-1]));
      uVar2 = (ulong)((byte)((unsigned char *)frame_88)[0] >> 1);
      if (((byte)((unsigned char *)frame_88)[0] & 1) != 0) {
        uVar2 = (*((ulong *)((char *)frame_88 + 0x8)));
      }
      if (uVar2 != 0) {
                    /* try { // try from 0040679c to 004067df has its CatchHandler @ 00406994 */
        this_00 = (Player *)ss_Player_create((ResourceManager *)0x0);
        plVar8[0xbc] = (long)this_00;
        ss_Player_setData(this_00,(void *)(((unsigned char *)self) + 0x4e8));
        ss_Player_play((Player *)plVar8[0xbc],(void *)((lift_string *)frame_88),0,0);
        *(undefined1 *)(plVar8[0xbc] + 0x555) = 1;
        lift_icall((void *)(*plVar8 + 0x1f8), plVar8,plVar8[0xbc]);
      }
      if ((long *)plVar8[0xbe] != (long *)0x0) {
        lift_icall((void *)(*(long *)plVar8[0xbe] + 8), plVar8[0xbe]);
        plVar8[0xbe] = 0;
      }
                    /* try { // try from 00406800 to 00406807 has its CatchHandler @ 00406990 */
      lift_string_lift_string(((lift_string *)frame_a0),(char *)(lVar13 + *piVar10));
      uVar2 = (ulong)((byte)((unsigned char *)frame_a0)[0] >> 1);
      if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
        uVar2 = (*((ulong *)((char *)frame_a0 + 0x8)));
      }
      if (uVar2 != 0) {
                    /* try { // try from 00406828 to 00406833 has its CatchHandler @ 0040698c */
        pp_Var6 = lift_tree_find_equal(*(void
                               **)(*(long *)(((unsigned char *)self) + 0x4e0) + 0x18),&p_Stack_70,
                             (void *)((lift_string *)frame_a0));
        if (*pp_Var6 == (void *)0x0) {
                    /* try { // try from 00406978 to 00406983 has its CatchHandler @ 00406988 */
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("map::at:  key not found");
        }
        lVar9 = *(long *)((char *)*pp_Var6 + 0x38);
        if (lVar9 != 0) {
                    /* try { // try from 00406844 to 0040690f has its CatchHandler @ 004069a4 */
          plVar5 = (long *)(lift_new(0xa0));
          plVar5[0xd] = 0;
          plVar5[3] = 0;
          plVar5[2] = 0;
          plVar5[5] = 0;
          plVar5[4] = 0;
          *plVar5 = (long)puVar1;
          plVar5[7] = 0;
          plVar5[6] = 0;
          plVar5[9] = 0;
          plVar5[8] = 0;
          plVar5[10] = 0;
          *(undefined1 *)(plVar5 + 0x10) = 1;
          *(undefined4 *)((long)plVar5 + 0x84) = 0;
          *(undefined1 *)((long)plVar5 + 0x89) = 1;
          plVar5[0x12] = 0;
          plVar5[0x13] = 0;
          plVar8[0xbe] = (long)plVar5;
          lift_icall((void *)(*plVar5 + 0x88), plVar5,plVar8 + 0xbf);
          lift_icall((void *)(*(long *)plVar8[0xbe] + 0x48), (long *)plVar8[0xbe],lVar9);
          *(undefined8 *)(plVar8[0xbe] + 0x98) = *(undefined8 *)(((unsigned char *)self) + 0x538);
          plVar5 = (long *)plVar8[0xbe];
          *(int *)puVar4 = *(int *)puVar4 + 1;
          tVar7 = time((time_t *)0x0);
          lift_icall((void *)(*plVar5 + 0x50), plVar5,*(int *)puVar4 + (long)tVar7);
          lift_icall((void *)(*(long *)plVar8[0xbe] + 0x78), plVar8[0xbe]);
          lift_icall((void *)(*(long *)plVar8[0xbe] + 0x18), plVar8[0xbe]);
          lift_icall((void *)(*(long *)plVar8[0xbe] + 0x28), (long *)plVar8[0xbe],0);
        }
      }
      if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_a0 + 0x10))));
      }
      if (((byte)((unsigned char *)frame_88)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_88 + 0x10))));
      }
      lVar12 = lVar12 + 1;
      piVar10 = (int *)(piVar10 + 7);
    } while (lVar12 < *(short *)(lVar11 + 0xc));
  }
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setPartsParentage(0x3066a4UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_setPartsParentage));
