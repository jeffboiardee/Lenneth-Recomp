#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// saveBinary @ 0x4a78c0

/* Debugs_saveBinary(unsigned char*, int, char const*, int) */

void __thiscall
Debugs_saveBinary__0x4a78c0(Debugs *self,uchar *param_1,int param_2,char *param_3,int param_4)

{
  long lVar1;
  long *plVar2;
  void *extraout_x1;
  void *extraout_x1_00;
    alignas(8) unsigned char frame_88[0x18];
  Data aDStack_70 [16];
  byte local_60 [16];
  void *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  cocos2d_Data_Data(aDStack_70);
                    /* try { // try from 004a7900 to 004a790b has its CatchHandler @ 004a7a6c */
  cocos2d_Data_fastSet(aDStack_70,param_1,(long)param_2);
  if (param_4 == 2) {
                    /* try { // try from 004a7988 to 004a7993 has its CatchHandler @ 004a7a18 */
    lift_string_lift_string(((lift_string *)frame_88),param_3);
                    /* try { // try from 004a7994 to 004a79ab has its CatchHandler @ 004a7a30 */
    plVar2 = (long *)cocos2d_FileUtils_getInstance();
    lift_icall((void *)(*plVar2 + 0x40), local_60,plVar2,((lift_string *)frame_88));
                    /* try { // try from 004a79ac to 004a79c3 has its CatchHandler @ 004a7a2c */
    plVar2 = (long *)cocos2d_FileUtils_getInstance();
    lift_icall((void *)(*plVar2 + 200), plVar2,aDStack_70,local_60);
  }
  else if (param_4 == 1) {
                    /* try { // try from 004a7954 to 004a795f has its CatchHandler @ 004a7a20 */
    lift_string_lift_string(((lift_string *)frame_88),param_3);
                    /* try { // try from 004a7960 to 004a796b has its CatchHandler @ 004a7a1c */
    fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_88),extraout_x1_00);
                    /* try { // try from 004a796c to 004a7983 has its CatchHandler @ 004a7a40 */
    plVar2 = (long *)cocos2d_FileUtils_getInstance();
    lift_icall((void *)(*plVar2 + 200), plVar2,aDStack_70,local_60);
  }
  else {
    if (param_4 != 0) goto LAB_004a79e4;
                    /* try { // try from 004a7920 to 004a792b has its CatchHandler @ 004a7a28 */
    lift_string_lift_string(((lift_string *)frame_88),param_3);
                    /* try { // try from 004a792c to 004a7937 has its CatchHandler @ 004a7a24 */
    fine_lib_Lib_FileManager_getSavePathStatic((Lib_FileManager *)((lift_string *)frame_88),extraout_x1);
                    /* try { // try from 004a7938 to 004a794f has its CatchHandler @ 004a7a44 */
    plVar2 = (long *)cocos2d_FileUtils_getInstance();
    lift_icall((void *)(*plVar2 + 200), plVar2,aDStack_70,local_60);
  }
  if ((local_60[0] & 1) != 0) {
    lift_delete(local_50);
  }
  if (((byte)((unsigned char *)frame_88)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_88 + 0x10))));
  }
LAB_004a79e4:
  cocos2d_Data_dtor(aDStack_70);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Debugs_saveBinary(0x3a78c0UL, (void *)static_cast<void (*)(Debugs *, uchar *, int, char *, int)>(&Debugs_saveBinary__0x4a78c0));
