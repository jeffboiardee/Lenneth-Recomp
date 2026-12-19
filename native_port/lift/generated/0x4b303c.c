#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addStringVpProgFunc @ 0x4b303c

/* GFontManager_addStringVpProgFunc(float, float, float, int, char const*) */

void GFontManager_addStringVpProgFunc(float param_1,float param_2,float param_3,int param_4,char *param_5)

{
  long lVar1;
  int iVar2;
    alignas(8) unsigned char frame_70[0x18];
  float local_58;
  float local_54;
  float local_50;
  float fStack_4c;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  iVar2 = GWindowManager_frameBufferOffsetY();
  local_50 = param_2 - (float)iVar2;
  local_58 = param_3;
  local_54 = param_3;
  fStack_4c = param_1;
  xpLibgpu_Ps1ToCocosPosWH(param_1,local_50,&fStack_4c,&local_50);
  xpLibgpu_Ps1ToCocosPosWH(param_3,param_3,&local_54,&local_58);
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2a90, 0, 8) & 1) == 0) &&
     (iVar2 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2a90, 0, 8)), iVar2 != 0)) {
                    /* try { // try from 004b3134 to 004b313f has its CatchHandler @ 004b3170 */
    FontManager_FontManager((FontManager *)lift_load(&PTR_singleton_00bc1d30, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__FontManager_00bc19d8, 0, 8),lift_load(&PTR_singleton_00bc1d30, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2a90, 0, 8));
  }
  lift_string_lift_string(((lift_string *)frame_70),param_5);
                    /* try { // try from 004b30d4 to 004b30e7 has its CatchHandler @ 004b3188 */
  FontManager_addStringOriginal((FontManager *)lift_load(&PTR_singleton_00bc1d30, 0, 8),(void *)((lift_string *)frame_70),fStack_4c,local_50,
             local_54,param_4);
  if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_70 + 0x10))));
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_GFontManager_addStringVpProgFunc(0x3b303cUL, (void *)static_cast<void (*)(float, float, float, int, char *)>(&GFontManager_addStringVpProgFunc));
