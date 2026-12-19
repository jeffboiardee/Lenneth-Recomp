#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addStringOriginal @ 0x4cfcf0

/* FontManager_addStringOriginal(lift_string const&, float, float, float, int) */

void __thiscall
FontManager_addStringOriginal(FontManager *self,void *param_1,float param_2,float param_3,float param_4,
          int param_5)

{
  if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x74] == '\0') {
    return;
  }
  LABEL_OBJECT_funcAddFontBuffer((int)((unsigned char *)self) + *(int *)(((unsigned char *)self) + 0x12c8) * 0x90 + 0xc90,param_2,param_3,param_4,
             *(int *)(((unsigned char *)self) + 0x12c8),(void *)(ulong)(uint)param_5,(Node *)param_1);
  return;
}


static lift_fn_register lift_reg_FontManager_addStringOriginal(0x3cfcf0UL, (void *)static_cast<void (*)(FontManager *, void *, float, float, float, int)>(&FontManager_addStringOriginal));
