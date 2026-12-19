#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// windowUpdateCorner @ 0x4ba104

/* CommonDialogWindowBase_windowUpdateCorner(CommonDialogWindowBase::PARTS_DATA*, int, int, int,
   int) */

void __thiscall
CommonDialogWindowBase_windowUpdateCorner(CommonDialogWindowBase *self,PARTS_DATA *param_1,int param_2,int param_3,int param_4,
          int param_5)

{
  long lVar1;
  float *pfVar2;
  long lVar3;
  long *plVar4;
  long lVar5;
  float fVar6;
  float local_70;
  float local_6c;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  lVar5 = **(long **)(((unsigned char *)self) + 8);
  lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x480), *(long **)param_1,param_3);
  if (param_2 == 3) {
    fVar6 = ABS(*(float *)(((unsigned char *)self) + 0x24) - (float)param_5);
    lVar3 = lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x158), *(long **)((unsigned char *)param_1));
    if (*(float *)(lVar3 + 4) <= fVar6) {
      lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x90), 0x3f800000,0x3f800000);
      plVar4 = (long *)(*(long **)param_1);
      pfVar2 = (float *)lift_icall((void *)(**(long **)(lVar5 + 0x60) + 0x158), *(long **)(lVar5 + 0x60));
      fVar6 = *pfVar2;
      lVar5 = lift_icall((void *)(**(long **)(lVar5 + 0x60) + 0x158), *(long **)(lVar5 + 0x60));
      local_6c = *(float *)(lVar5 + 4) + (float)param_5;
      local_70 = (float)param_4 - fVar6;
                    /* try { // try from 004ba3ec to 004ba3f7 has its CatchHandler @ 004ba400 */
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_70);
    }
    else {
      lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x90), 0x3f800000,fVar6 / *(float *)(lVar3 + 4));
      plVar4 = (long *)(*(long **)param_1);
      pfVar2 = (float *)lift_icall((void *)(**(long **)(lVar5 + 0x60) + 0x158), *(long **)(lVar5 + 0x60));
      local_6c = *(float *)(((unsigned char *)self) + 0x24);
      local_70 = (float)param_4 - *pfVar2;
                    /* try { // try from 004ba294 to 004ba29f has its CatchHandler @ 004ba408 */
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_70);
    }
  }
  else if (param_2 == 2) {
    fVar6 = ABS(*(float *)(((unsigned char *)self) + 0x24) - (float)param_5);
    lVar3 = lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x158), *(long **)((unsigned char *)param_1));
    if (*(float *)(lVar3 + 4) <= fVar6) {
      lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x90), 0x3f800000,0x3f800000);
      plVar4 = (long *)(*(long **)param_1);
      lVar5 = lift_icall((void *)(**(long **)(lVar5 + 0x40) + 0x158), *(long **)(lVar5 + 0x40));
      local_6c = *(float *)(lVar5 + 4) + (float)param_5;
      local_70 = (float)param_4;
                    /* try { // try from 004ba380 to 004ba38b has its CatchHandler @ 004ba404 */
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_70);
    }
    else {
      lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x90), 0x3f800000,fVar6 / *(float *)(lVar3 + 4));
      local_6c = *(float *)(((unsigned char *)self) + 0x24);
      local_70 = (float)param_4;
                    /* try { // try from 004ba214 to 004ba21b has its CatchHandler @ 004ba40c */
      lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x98), *(long **)param_1,&local_70);
    }
  }
  else {
    if (param_2 == 1) {
      plVar4 = (long *)(*(long **)param_1);
      pfVar2 = (float *)lift_icall((void *)(**(long **)(lVar5 + 0x20) + 0x158), *(long **)(lVar5 + 0x20));
      local_6c = (float)param_5;
      local_70 = (float)param_4 - *pfVar2;
                    /* try { // try from 004ba1a8 to 004ba1b3 has its CatchHandler @ 004ba414 */
      lift_icall((void *)(*plVar4 + 0x98), plVar4,&local_70);
    }
    else {
      local_70 = (float)param_4;
      local_6c = (float)param_5;
                    /* try { // try from 004ba2bc to 004ba2c3 has its CatchHandler @ 004ba410 */
      lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x98), *(long **)param_1,&local_70);
    }
    fVar6 = *(float *)(((unsigned char *)self) + 0x24);
    lVar5 = lift_icall((void *)(**(long **)((unsigned char *)param_1) + 0x158), *(long **)((unsigned char *)param_1));
    if (*(float *)(lVar5 + 4) <= ABS(fVar6 - (float)param_5)) {
      lVar3 = **(long **)param_1;
      fVar6 = 1.0;
    }
    else {
      lVar3 = **(long **)param_1;
      fVar6 = ABS(fVar6 - (float)param_5) / *(float *)(lVar5 + 4);
    }
    lift_icall((void *)(lVar3 + 0x90), 0x3f800000,fVar6);
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_windowUpdateCorner(0x3ba104UL, (void *)static_cast<void (*)(CommonDialogWindowBase *, PARTS_DATA *, int, int, int, int)>(&CommonDialogWindowBase_windowUpdateCorner));
