#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// toUtf8Str @ 0x4fc154

/* MessageAccess_toUtf8Str(unsigned int, char*) */

char * MessageAccess_toUtf8Str(uint param_1,char *param_2)

{
  char *pcVar1;
  
  pcVar1 = (char *)(&DAT_00d47bf0);
  if (param_2 != (char *)0x0) {
    pcVar1 = (char *)(param_2);
  }
  Utf8Helper_setUtf8Ch(param_1,pcVar1);
  return pcVar1;
}


static lift_fn_register lift_reg_MessageAccess_toUtf8Str(0x3fc154UL, (void *)static_cast<char * (*)(uint, char *)>(&MessageAccess_toUtf8Str));
