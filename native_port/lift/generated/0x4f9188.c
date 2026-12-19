#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUtf8Ch @ 0x4f9188

/* Utf8Helper_setUtf8Ch(unsigned int, char*) */

char * Utf8Helper_setUtf8Ch(uint param_1,char *param_2)

{
  byte bVar1;
  byte bVar2;
  char *pcVar3;
  
  bVar1 = (byte)param_1;
  if (param_1 < 0x80) {
    *param_2 = bVar1;
    param_2[1] = '\0';
    return param_2 + 1;
  }
  if (param_1 < 0x800) {
    *param_2 = (byte)(param_1 >> 6) | 0xc0;
    pcVar3 = (char *)(param_2 + 2);
    param_2[1] = bVar1 & 0x3f | 0x80;
  }
  else if (param_1 >> 0x10 == 0) {
    *param_2 = (byte)(param_1 >> 0xc) | 0xe0;
    param_2[1] = (byte)(param_1 >> 6) & 0x3f | 0x80;
    pcVar3 = (char *)(param_2 + 3);
    param_2[2] = bVar1 & 0x3f | 0x80;
  }
  else if (param_1 >> 0x15 == 0) {
    *param_2 = (byte)(param_1 >> 0x12) | 0xf0;
    param_2[1] = (byte)(param_1 >> 0xc) & 0x3f | 0x80;
    param_2[2] = (byte)(param_1 >> 6) & 0x3f | 0x80;
    pcVar3 = (char *)(param_2 + 4);
    param_2[3] = bVar1 & 0x3f | 0x80;
  }
  else {
    bVar2 = (byte)(param_1 >> 0x18);
    if (param_1 >> 0x1e == 0) {
      *param_2 = bVar2 | 0xf8;
      param_2[1] = (byte)(param_1 >> 0x12) & 0x3f | 0x80;
      param_2[2] = (byte)(param_1 >> 0xc) & 0x3f | 0x80;
      param_2[3] = (byte)(param_1 >> 6) & 0x3f | 0x80;
      pcVar3 = (char *)(param_2 + 5);
      param_2[4] = bVar1 & 0x3f | 0x80;
    }
    else {
      pcVar3 = (char *)(param_2 + 6);
      *param_2 = bVar2 >> 6 | 0xfc;
      param_2[1] = bVar2 & 0x3f | 0x80;
      param_2[2] = (byte)(param_1 >> 0x12) & 0x3f | 0x80;
      param_2[3] = (byte)(param_1 >> 0xc) & 0x3f | 0x80;
      param_2[4] = (byte)(param_1 >> 6) & 0x3f | 0x80;
      param_2[5] = bVar1 & 0x3f | 0x80;
    }
  }
  *pcVar3 = '\0';
  return pcVar3;
}


static lift_fn_register lift_reg_Utf8Helper_setUtf8Ch(0x3f9188UL, (void *)static_cast<char * (*)(uint, char *)>(&Utf8Helper_setUtf8Ch));
