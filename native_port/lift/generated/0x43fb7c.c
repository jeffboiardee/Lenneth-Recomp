#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// enableControl @ 0x43fb7c

/* CMenuTitle_enableControl(bool) */

void __thiscall CMenuTitle_enableControl(CMenuTitle *self,bool param_1)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 0x118);
  ((unsigned char *)self)[0x180] = (unsigned char)param_1;
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x120);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x128);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x130);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x138);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x140);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x148);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  lVar1 = *(long *)(((unsigned char *)self) + 0x150);
  if ((lVar1 != 0) && (*(char *)(lVar1 + 5) != '\0')) {
    *(bool *)(lVar1 + 6) = param_1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuTitle_enableControl(0x33fb7cUL, (void *)static_cast<void (*)(CMenuTitle *, bool)>(&CMenuTitle_enableControl));
