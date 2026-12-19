#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateDrawWin @ 0x4aec3c

/* WindowManager_WINDOW_DATA_updateDrawWin() */

void __thiscall WindowManager_WINDOW_DATA_updateDrawWin(WINDOW_DATA *self)

{
  long lVar1;
  float *pfVar2;
  long *plVar3;
  long lVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float local_98;
  float fStack_94;
  long local_88;
  
  lVar1 = tpidr_el0;
  local_88 = *(long *)(lVar1 + 0x28);
  lVar4 = (long)*(int *)(((unsigned char *)self) + 0xf4);
  if (*(int *)(((unsigned char *)self) + 0xf4) < 3) {
    fVar7 = *(float *)self;
    fVar9 = *(float *)(((unsigned char *)self) + 4);
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0xd0));
    fVar6 = *(float *)(((unsigned char *)self) + 8) + 2.0;
    fVar5 = *(float *)(((unsigned char *)self) + 0xc) + 2.0;
    cocos2d_Rect_Rect((Rect *)&local_98,0.0,0.0,fVar6,fVar5);
                    /* try { // try from 004aecb8 to 004aecc3 has its CatchHandler @ 004af008 */
    lift_icall((void *)(*plVar3 + 0x540), plVar3,&local_98);
    fVar7 = fVar7 + -1.0;
    fVar9 = fVar9 + -1.0;
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar9;
                    /* try { // try from 004aecf0 to 004aecfb has its CatchHandler @ 004af004 */
      local_98 = fVar7;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0xd8));
    pfVar2 = (float *)lift_icall((void *)(*plVar3 + 0x158), plVar3);
    lift_icall((void *)(*plVar3 + 0x90), fVar6 / *pfVar2,fVar5 / pfVar2[1],plVar3);
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar9;
                    /* try { // try from 004aed4c to 004aed57 has its CatchHandler @ 004af000 */
      local_98 = fVar7;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x10));
    fVar8 = fVar7 + -6.0;
    fVar10 = fVar9 + -6.0;
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar10;
                    /* try { // try from 004aed8c to 004aed93 has its CatchHandler @ 004aeffc */
      local_98 = fVar8;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x18));
    fVar6 = fVar7 + fVar6 + 6.0 + -20.0;
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar10;
                    /* try { // try from 004aedcc to 004aedd3 has its CatchHandler @ 004aeff8 */
      local_98 = fVar6;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x20));
    fVar5 = fVar9 + fVar5 + 6.0 + -20.0;
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar5;
                    /* try { // try from 004aee08 to 004aee0f has its CatchHandler @ 004aeff4 */
      local_98 = fVar8;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x28));
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar5;
                    /* try { // try from 004aee34 to 004aee3b has its CatchHandler @ 004aeff0 */
      local_98 = fVar6;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x30));
    fVar9 = fVar8 + 20.0;
    fVar7 = fVar6 - fVar9;
    if (fVar6 - fVar9 <= 1e-05) {
      fVar7 = 1e-05;
    }
    lift_icall((void *)(*plVar3 + 0x90), fVar7 * 0.0625,0x3f800000,plVar3);
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar10;
                    /* try { // try from 004aeea4 to 004aeeaf has its CatchHandler @ 004aefec */
      local_98 = fVar9;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x38));
    lift_icall((void *)(*plVar3 + 0x90), fVar7 * 0.0625,0x3f800000,plVar3);
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar5;
                    /* try { // try from 004aeeec to 004aeef7 has its CatchHandler @ 004aefe8 */
      local_98 = fVar9;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x40));
    fVar10 = fVar10 + 20.0;
    fVar7 = fVar5 - fVar10;
    if (fVar5 - fVar10 <= 1e-05) {
      fVar7 = 1e-05;
    }
    lift_icall((void *)(*plVar3 + 0x90), 0x3f800000,fVar7 * 0.0625,plVar3);
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar10;
                    /* try { // try from 004aef50 to 004aef5b has its CatchHandler @ 004aefe4 */
      local_98 = fVar6;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + lVar4 * 0x40 + 0x48));
    lift_icall((void *)(*plVar3 + 0x90), 0x3f800000,fVar7 * 0.0625,plVar3);
    if (plVar3 != (long *)0x0) {
      fStack_94 = 719.0 - fVar10;
                    /* try { // try from 004aef98 to 004aefa3 has its CatchHandler @ 004aefe0 */
      local_98 = fVar8;
      lift_icall((void *)(*plVar3 + 0x98), plVar3,&local_98);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_updateDrawWin(0x3aec3cUL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_updateDrawWin));
