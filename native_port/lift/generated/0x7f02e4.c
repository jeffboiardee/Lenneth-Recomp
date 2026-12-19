#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_007f02e4 @ 0x7f02e4

void FUN_007f02e4(void) LIFT_C_LABEL("FUN_007f02e4");
void FUN_007f02e4(void)

{
  long lVar1;
  GLProgram *pGVar2;
  GLProgramCache *self;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if ((DAT_00d87288 & 1) == 0) {
    self = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
    lift_string_lift_string(((lift_string *)frame_50),*(char **)lift_load(&PTR_SHADER_NAME_POSITION_U_COLOR_00bc5e00, 0, 8));
                    /* try { // try from 007f032c to 007f0337 has its CatchHandler @ 007f0400 */
    *(uint64_t *)&DAT_00d87280 = (uint64_t)((GLProgram *)cocos2d_GLProgramCache_getGLProgram(self,(void *)((lift_string *)frame_50))
    );
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
    cocos2d_Ref_retain((Ref *)lift_load(&DAT_00d87280, 0, 8));
    pGVar2 = (decltype(pGVar2))lift_load(&DAT_00d87280, 0, 8);
    lift_string_lift_string(((lift_string *)frame_50),"u_color");
                    /* try { // try from 007f036c to 007f0377 has its CatchHandler @ 007f03fc */
    *(uint32_t *)&DAT_00c14ae8 = (uint32_t)(cocos2d_GLProgram_getUniformLocation(pGVar2,(void *)((lift_string *)frame_50)));
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
    pGVar2 = (decltype(pGVar2))lift_load(&DAT_00d87280, 0, 8);
    lift_string_lift_string(((lift_string *)frame_50),"u_pointSize");
                    /* try { // try from 007f03a4 to 007f03af has its CatchHandler @ 007f03f8 */
    *(uint32_t *)&DAT_00c14aec = (uint32_t)(cocos2d_GLProgram_getUniformLocation(pGVar2,(void *)((lift_string *)frame_50)));
    if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_50 + 0x10))));
    }
    DAT_00d87288 = 1;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_007f02e4(0x6f02e4UL, (void *)static_cast<void (*)()>(&FUN_007f02e4));
