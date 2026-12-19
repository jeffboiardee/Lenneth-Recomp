#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long lift_string_append(...);
// getOSConvertPath @ 0x3f5d24

/* fine_lib_Lib_FileManager_getOSConvertPath(lift_string const&) */

void __thiscall
fine_lib_Lib_FileManager_getOSConvertPath(Lib_FileManager *self,void *param_1)

{
  ulong uVar1;
  Lib_FileManager *pLVar2;
  lift_string *in_x8;
  
  *(undefined8 *)in_x8 = 0;
  *(undefined8 *)(in_x8 + 8) = 0;
  *(undefined8 *)(in_x8 + 0x10) = 0;
  uVar1 = *(ulong *)(((unsigned char *)self) + 8);
  pLVar2 = (Lib_FileManager *)(*(Lib_FileManager **)(((unsigned char *)self) + 0x10));
  if ((*(unsigned char *)self & 1) == 0) {
    pLVar2 = (Lib_FileManager *)(((unsigned char *)self) + 1);
    uVar1 = (ulong)(*(unsigned char *)self >> 1);
  }
                    /* try { // try from 003f5d54 to 003f5d5b has its CatchHandler @ 003f5d68 */
  lift_string_append(in_x8,(char *)pLVar2,uVar1);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_FileManager_getOSConvertPath(0x2f5d24UL, (void *)static_cast<void (*)(Lib_FileManager *, void *)>(&fine_lib_Lib_FileManager_getOSConvertPath));
