#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x7f02e0

/* lift_c_cocos2d_DrawPrimitives_init() */

void cocos2d_DrawPrimitives_init(void) LIFT_C_LABEL("cocos2d_DrawPrimitives_init");
/* lift_c_cocos2d_DrawPrimitives_init() */

void cocos2d_DrawPrimitives_init(void)

{
  long lVar1;
  GLProgram *pGVar2;
  GLProgramCache *self;
  lift_string abStack_50 [16];
  void *pvStack_40;
  long lStack_38;
  
  lVar1 = tpidr_el0;
  lStack_38 = *(long *)(lVar1 + 0x28);
  if ((DAT_00d87288 & 1) == 0) {
    self = (GLProgramCache *)cocos2d_GLProgramCache_getInstance();
    lift_string_lift_string(abStack_50,*(char **)lift_load(&PTR_SHADER_NAME_POSITION_U_COLOR_00bc5e00, 0, 8));
    *(uint64_t *)&DAT_00d87280 = (uint64_t)((GLProgram *)cocos2d_GLProgramCache_getGLProgram(self,(void *)abStack_50));
    if (((byte)(uintptr_t)abStack_50[0] & 1) != 0) {
      lift_delete(pvStack_40);
    }
    cocos2d_Ref_retain((Ref *)lift_load(&DAT_00d87280, 0, 8));
    pGVar2 = (decltype(pGVar2))lift_load(&DAT_00d87280, 0, 8);
    lift_string_lift_string(abStack_50,"u_color");
    DAT_00c14ae8 = cocos2d_GLProgram_getUniformLocation(pGVar2,(void *)abStack_50);
    if (((byte)(uintptr_t)abStack_50[0] & 1) != 0) {
      lift_delete(pvStack_40);
    }
    pGVar2 = (decltype(pGVar2))lift_load(&DAT_00d87280, 0, 8);
    lift_string_lift_string(abStack_50,"u_pointSize");
    DAT_00c14aec = cocos2d_GLProgram_getUniformLocation(pGVar2,(void *)abStack_50);
    if (((byte)(uintptr_t)abStack_50[0] & 1) != 0) {
      lift_delete(pvStack_40);
    }
    DAT_00d87288 = 1;
  }
  if (*(long *)(lVar1 + 0x28) != lStack_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_DrawPrimitives_init_6f02e0(0x6f02e0UL, (void *)static_cast<void (*)()>(&cocos2d_DrawPrimitives_init));
