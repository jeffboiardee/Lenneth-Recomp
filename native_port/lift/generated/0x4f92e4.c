#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// prevUtf8ChPtr @ 0x4f92e4

/* Utf8Helper_prevUtf8ChPtr(char const*) */

byte * Utf8Helper_prevUtf8ChPtr(char *param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)param_1;
  if (param_1 != (char *)0x0) {
    pbVar2 = (byte *)(param_1 + -1);
    bVar1 = *pbVar2;
    if ((char)bVar1 < '\0') {
      if (bVar1 < 0xe0) {
        return (byte *)(param_1 + -2);
      }
      if (bVar1 < 0xf0) {
        return (byte *)(param_1 + -3);
      }
      if (bVar1 < 0xf8) {
        return (byte *)(param_1 + -4);
      }
      if (bVar1 < 0xfc) {
        return (byte *)(param_1 + -5);
      }
      return (byte *)(param_1 + -6);
    }
  }
  return pbVar2;
}


static lift_fn_register lift_reg_Utf8Helper_prevUtf8ChPtr(0x3f92e4UL, (void *)static_cast<byte * (*)(char *)>(&Utf8Helper_prevUtf8ChPtr));
