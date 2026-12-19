#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawMessage @ 0x4b8c54

/* drawMessage(float, float, float, int, unsigned char, unsigned char, int, unsigned char, int,
   unsigned char, int) */

void drawMessage(float param_1,float param_2,float param_3,int param_4,uchar param_5,uchar param_6,
                int param_7,uchar param_8,int param_9,uchar param_10,int param_11)

{
  long lVar1;
  int iVar2;
  float local_78;
  float local_74;
  float local_70;
  float fStack_6c;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  local_78 = param_3;
  local_74 = param_3;
  local_70 = param_2;
  fStack_6c = param_1;
  xpLibgpu_Ps1ToCocosPosXY(param_1,param_2 + -2.0,&fStack_6c,&local_70);
  xpLibgpu_Ps1ToCocosPosWH(param_3,param_3,&local_74,&local_78);
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc1b18, 0, 8) & 1) == 0) &&
     (iVar2 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc1b18, 0, 8)), iVar2 != 0)) {
                    /* try { // try from 004b8d60 to 004b8d6b has its CatchHandler @ 004b8d9c */
    TitleFontManager_TitleFontManager((TitleFontManager *)lift_load(&PTR_singleton_00bc1200, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__TitleFontManager_00bc2680, 0, 8),lift_load(&PTR_singleton_00bc1200, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc1b18, 0, 8));
  }
  TitleFontManager_drawMessage(fStack_6c,local_70,local_74,*(int *)PTR_singleton_00bc1200,(uchar)param_4,param_5,
             (uint)param_6,(uchar)param_7,(uint)param_8,(uchar)param_9,(uint)param_10);
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_drawMessage(0x3b8c54UL, (void *)static_cast<void (*)(float, float, float, int, uchar, uchar, int, uchar, int, uchar, int)>(&drawMessage));
