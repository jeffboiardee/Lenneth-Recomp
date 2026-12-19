#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_ConnectProt @ 0x3f36ec

/* fine_lib_Lib_ConnectProt_Lib_ConnectProt() */

void __thiscall fine_lib_Lib_ConnectProt_Lib_ConnectProt(Lib_ConnectProt *self)

{
  *(undefined4 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5038) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x5040) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5048) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5058) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5050) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  memset(((unsigned char *)self) + 0x38,0,0x5000);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_ConnectProt_Lib_ConnectProt(0x2f36ecUL, (void *)static_cast<void (*)(Lib_ConnectProt *)>(&fine_lib_Lib_ConnectProt_Lib_ConnectProt));
