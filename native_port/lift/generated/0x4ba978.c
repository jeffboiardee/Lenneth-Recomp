#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// windowUpdateInner @ 0x4ba978

/* CommonDialogWindowBase_windowUpdateInner() */

void __thiscall CommonDialogWindowBase_windowUpdateInner(CommonDialogWindowBase *self)

{
  undefined8 *puVar1;
  long lVar2;
  float *pfVar3;
  long lVar4;
  int iVar5;
  code *pcVar6;
  long *plVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float local_88;
  float fStack_84;
  long local_78;
  
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)**(long **)(((unsigned char *)self) + 8);
  plVar7 = (long *)(*(long **)(*(long **)(((unsigned char *)self) + 8))[1]);
  pfVar3 = (float *)lift_icall((void *)(*(long *)*puVar1 + 0x158), *puVar1);
  fVar15 = *pfVar3;
  lVar4 = lift_icall((void *)(*(long *)*puVar1 + 0x158), (long *)*puVar1);
  fVar16 = *(float *)(lVar4 + 4);
  fVar8 = (float)lift_icall((void *)(*(long *)*puVar1 + 0xd0), (long *)*puVar1);
  fVar9 = (float)lift_icall((void *)(*(long *)*puVar1 + 0xe0), *puVar1);
  fVar10 = (float)lift_icall((void *)(*(long *)puVar1[0xc] + 0xd0), puVar1[0xc]);
  fVar11 = (float)lift_icall((void *)(*(long *)puVar1[8] + 0xd0), puVar1[8]);
  fVar12 = (float)lift_icall((void *)(*(long *)puVar1[4] + 0xe0), puVar1[4]);
  fVar13 = (float)lift_icall((void *)(*(long *)puVar1[0xc] + 0xe0), puVar1[0xc]);
  if (*(int *)(((unsigned char *)self) + 0x198) == 0) {
    fVar9 = fVar9 - fVar16;
    fVar14 = (fVar10 - fVar11) - fVar15;
    fVar16 = (fVar12 - fVar13) - fVar16;
  }
  else {
    fVar14 = fVar15 + -10.0;
    fVar9 = fVar9 + -5.0;
    fVar15 = 5.0;
    fVar14 = fVar14 + (fVar10 - fVar11);
    fVar16 = fVar16 + -10.0 + (fVar12 - fVar13);
  }
  fVar10 = *(float *)(((unsigned char *)self) + 0x2c);
  fVar11 = *(float *)(((unsigned char *)self) + 0x24);
  lVar4 = lift_icall((void *)(*(long *)*puVar1 + 0x158), *puVar1);
  if (*(float *)(lVar4 + 4) <= ABS(fVar11 - (fVar11 + fVar10 * 0.5))) {
    iVar5 = *(int *)(*(long *)(((unsigned char *)self) + 8) + 0x24);
    if (*(int *)(((unsigned char *)self) + 0x198) == 0) {
      pcVar6 = (code *)(*(void **)(*plVar7 + 0x480));
      iVar5 = (int)((float)iVar5 * 0.85);
    }
    else {
      pcVar6 = (code *)(*(void **)(*plVar7 + 0x480));
    }
    lift_fcall((unsigned long)((unsigned long)pcVar6), plVar7,iVar5);
    cocos2d_Rect_Rect((Rect *)&local_88,0.0,0.0,fVar14,fVar16);
                    /* try { // try from 004babcc to 004babd7 has its CatchHandler @ 004badf4 */
    lift_icall((void *)(*plVar7 + 0x540), plVar7,&local_88);
                    /* try { // try from 004babe4 to 004babef has its CatchHandler @ 004badf0 */
    local_88 = fVar8 + fVar15;
    fStack_84 = fVar9;
    lift_icall((void *)(*plVar7 + 0x98), plVar7,&local_88);
  }
  else if (*(int *)(((unsigned char *)self) + 0x198) == 0) {
    lift_icall((void *)(*plVar7 + 0x480), plVar7,0);
  }
  else {
    lift_icall((void *)(*plVar7 + 0x480), plVar7,*(undefined4 *)(*(long *)(((unsigned char *)self) + 8) + 0x24));
    fVar10 = (float)lift_icall((void *)(*(long *)puVar1[4] + 0x68), puVar1[4]);
    cocos2d_Rect_Rect((Rect *)&local_88,0.0,0.0,fVar14,(fVar16 + 1.0) * fVar10);
                    /* try { // try from 004bab28 to 004bab33 has its CatchHandler @ 004badec */
    lift_icall((void *)(*plVar7 + 0x540), plVar7,&local_88);
    fStack_84 = fVar9 + 1.0;
                    /* try { // try from 004bab44 to 004bab4f has its CatchHandler @ 004bade8 */
    local_88 = fVar8 + fVar15;
    lift_icall((void *)(*plVar7 + 0x98), plVar7,&local_88);
  }
  fVar8 = (float)lift_icall((void *)(*(long *)*puVar1 + 0xd0), *puVar1);
  fVar9 = (float)lift_icall((void *)(*(long *)*puVar1 + 0xe0), *puVar1);
  fVar10 = (float)lift_icall((void *)(*(long *)puVar1[4] + 0xd0), puVar1[4]);
  fVar11 = (float)lift_icall((void *)(*(long *)*puVar1 + 0xd0), *puVar1);
  fVar12 = (float)lift_icall((void *)(*(long *)puVar1[4] + 0xe0), puVar1[4]);
  fVar13 = (float)lift_icall((void *)(*(long *)puVar1[0xc] + 0xe0), puVar1[0xc]);
  pfVar3 = (float *)lift_icall((void *)(*(long *)*puVar1 + 0x158), *puVar1);
  fVar16 = *pfVar3;
  lVar4 = lift_icall((void *)(*(long *)*puVar1 + 0x158), (long *)*puVar1);
  fVar14 = *(float *)(lVar4 + 4);
  fVar15 = (float)lift_icall((void *)(*(long *)*puVar1 + 0x68), (long *)*puVar1);
  fVar12 = (fVar12 - fVar13) + fVar14 * fVar15 + -10.0;
  fVar10 = (fVar10 - fVar11) + fVar16 + -10.0;
  ScissorNode_setScissorPosition(*(ScissorNode **)(*(long *)(((unsigned char *)self) + 8) + 0x10),fVar8 + 5.0,fVar9 + -5.0);
  ScissorNode_setScissorSize(*(ScissorNode **)(*(long *)(((unsigned char *)self) + 8) + 0x10),fVar10,fVar12);
  if (*(int *)(((unsigned char *)self) + 0x198) != 0) {
    plVar7 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
    cocos2d_Rect_Rect((Rect *)&local_88,0.0,0.0,fVar10,fVar12);
                    /* try { // try from 004bad28 to 004bad33 has its CatchHandler @ 004badfc */
    lift_icall((void *)(*plVar7 + 0x540), plVar7,&local_88);
    plVar7 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
                    /* try { // try from 004bad4c to 004bad53 has its CatchHandler @ 004badf8 */
    local_88 = fVar8 + 5.0;
    fStack_84 = fVar9 + -5.0;
    lift_icall((void *)(*plVar7 + 0x98), plVar7,&local_88);
    plVar7 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
    lift_icall((void *)(*plVar7 + 0x138), plVar7,lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8));
    plVar7 = (long *)(*(long **)(*(long *)(*(long *)(((unsigned char *)self) + 8) + 8) + 8));
    lift_icall((void *)(*plVar7 + 0x480), plVar7,(long)(((float)*(int *)(*(long *)(((unsigned char *)self) + 8) + 0x24) / 255.0) * 96.0));
  }
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_windowUpdateInner(0x3ba978UL, (void *)static_cast<void (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_windowUpdateInner));
