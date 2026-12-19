#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c738 @ 0x98c738

int FUN_0098c738(long *param_1,char *param_2) LIFT_C_LABEL("FUN_0098c738");
int FUN_0098c738(long *param_1,char *param_2)

{
  int iVar1;
  char *__format;
  char *pcVar2;
  long lVar3;
  
  lVar3 = *param_1;
  iVar1 = *(int *)(lVar3 + 0x28);
  if ((iVar1 < 1) || (*(int *)(lVar3 + 0x90) < iVar1)) {
    if ((*(long *)(lVar3 + 0x98) != 0) &&
       ((*(int *)(lVar3 + 0xa0) <= iVar1 && (iVar1 <= *(int *)(lVar3 + 0xa4))))) {
      __format = (char *)(*(char **)(*(long *)(lVar3 + 0x98) + (long)(iVar1 - *(int *)(lVar3 + 0xa0)) * 8));
      goto joined_r0x0098c78c;
    }
  }
  else {
    __format = (char *)(*(char **)(*(long *)(lVar3 + 0x88) + (long)iVar1 * 8));
joined_r0x0098c78c:
    if (__format != (char *)0x0) goto LAB_0098c790;
  }
  *(int *)(lVar3 + 0x2c) = iVar1;
  __format = (char *)**(undefined8 **)(lVar3 + 0x88);
LAB_0098c790:
  pcVar2 = (char *)(__format);
  do {
    if (*pcVar2 == '\0') {
LAB_0098c7b0:
      iVar1 = sprintf(param_2,__format,(ulong)*(uint *)(lVar3 + 0x2c),(ulong)*(uint *)(lVar3 + 0x30)
                      ,(ulong)*(uint *)(lVar3 + 0x34),(ulong)*(uint *)(lVar3 + 0x38),
                      (ulong)*(uint *)(lVar3 + 0x3c),(ulong)*(uint *)(lVar3 + 0x40),
                      *(undefined4 *)(lVar3 + 0x44),*(undefined4 *)(lVar3 + 0x48));
      return iVar1;
    }
    if (*pcVar2 == '%') {
      if (pcVar2[1] == 's') {
        iVar1 = sprintf(param_2,__format,lVar3 + 0x2c);
        return iVar1;
      }
      goto LAB_0098c7b0;
    }
    pcVar2 = (char *)(pcVar2 + 1);
  } while( true );
}


static lift_fn_register lift_reg_FUN_0098c738(0x88c738UL, (void *)static_cast<int (*)(long *, char *)>(&FUN_0098c738));
