#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetActionBuffer @ 0x50e784

/* Camp_GetActionBuffer() */

long * Camp_GetActionBuffer(void)

{
  long *plVar1;
  int iVar2;
  
  plVar1 = (long *)(*(long **)lift_load(&PTR_pActionHead_00bc1d20, 0, 8));
  if (plVar1 != (long *)0x0) {
    iVar2 = 0x60;
    do {
      if (*plVar1 == 0) {
        plVar1[0x25] = 0;
        plVar1[0x24] = 0;
        plVar1[0x27] = 0;
        plVar1[0x26] = 0;
        plVar1[0x21] = 0;
        plVar1[0x20] = 0;
        plVar1[0x23] = 0;
        plVar1[0x22] = 0;
        plVar1[0x1d] = 0;
        plVar1[0x1c] = 0;
        plVar1[0x1f] = 0;
        plVar1[0x1e] = 0;
        plVar1[0x19] = 0;
        plVar1[0x18] = 0;
        plVar1[0x1b] = 0;
        plVar1[0x1a] = 0;
        plVar1[0x15] = 0;
        plVar1[0x14] = 0;
        plVar1[0x17] = 0;
        plVar1[0x16] = 0;
        plVar1[0x11] = 0;
        plVar1[0x10] = 0;
        plVar1[0x13] = 0;
        plVar1[0x12] = 0;
        plVar1[0xd] = 0;
        plVar1[0xc] = 0;
        plVar1[0xf] = 0;
        plVar1[0xe] = 0;
        plVar1[9] = 0;
        plVar1[8] = 0;
        plVar1[0xb] = 0;
        plVar1[10] = 0;
        plVar1[5] = 0;
        plVar1[4] = 0;
        plVar1[7] = 0;
        plVar1[6] = 0;
        plVar1[1] = 0;
        *plVar1 = 0;
        plVar1[3] = 0;
        plVar1[2] = 0;
        return plVar1;
      }
      iVar2 = iVar2 + -1;
      plVar1 = (long *)(plVar1 + 0x28);
    } while (iVar2 != 0);
  }
  return (long *)0x0;
}


static lift_fn_register lift_reg_Camp_GetActionBuffer(0x40e784UL, (void *)static_cast<long * (*)()>(&Camp_GetActionBuffer));
