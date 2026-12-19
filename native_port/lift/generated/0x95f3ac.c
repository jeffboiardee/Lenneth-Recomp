#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_image @ 0x95f3ac

void lift_c_png_read_image(long param_1,long param_2) LIFT_C_LABEL("png_read_image");
void lift_c_png_read_image(long param_1,long param_2)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  int iVar5;
  
  if (param_1 != 0) {
    if ((*(uint *)(param_1 + 0x168) >> 6 & 1) == 0) {
      iVar3 = png_set_interlace_handling();
      png_start_read_image(param_1);
    }
    else {
      if ((*(char *)(param_1 + 0x2ac) != '\0') && ((*(uint *)(param_1 + 0x16c) >> 1 & 1) == 0)) {
        png_warning(param_1,"Interlace handling should be turned on when using png_read_image");
        *(undefined4 *)(param_1 + 0x238) = *(undefined4 *)(param_1 + 0x234);
      }
      iVar3 = png_set_interlace_handling(param_1);
    }
    uVar2 = *(uint *)(param_1 + 0x234);
    iVar5 = 0;
    if (0 < iVar3) {
      do {
        lVar4 = 0;
        if (uVar2 != 0) {
          do {
            lVar1 = lVar4 * 8;
            lVar4 = lVar4 + 1;
            png_read_row(param_1,*(undefined8 *)(param_2 + lVar1),0);
          } while ((uint)lVar4 < uVar2);
        }
        iVar5 = iVar5 + 1;
      } while (iVar5 != iVar3);
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_read_image_85f3ac(0x85f3acUL, (void *)static_cast<void (*)(long, long)>(&lift_c_png_read_image));
