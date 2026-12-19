#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_warning @ 0x958280

ulong lift_c_png_warning(long param_1,char *param_2) LIFT_C_LABEL("png_warning");
ulong lift_c_png_warning(long param_1,char *param_2)

{
  FILE *param0;
  uint uVar1;
  ulong uVar2;
  char *pcVar3;
  
  if (param_1 != 0) {
    pcVar3 = (char *)(param_2);
    if (((((*param_2 == '#') && (pcVar3 = param_2 + 1, param_2[1] != ' ')) &&
         (pcVar3 = param_2 + 2, param_2[2] != ' ')) &&
        ((((pcVar3 = param_2 + 3, param_2[3] != ' ' && (pcVar3 = param_2 + 4, param_2[4] != ' ')) &&
          ((pcVar3 = param_2 + 5, param_2[5] != ' ' &&
           ((pcVar3 = param_2 + 6, param_2[6] != ' ' && (pcVar3 = param_2 + 7, param_2[7] != ' '))))
          )) && (pcVar3 = param_2 + 8, param_2[8] != ' ')))) &&
       ((((pcVar3 = param_2 + 9, param_2[9] != ' ' && (pcVar3 = param_2 + 10, param_2[10] != ' '))
         && (pcVar3 = param_2 + 0xb, param_2[0xb] != ' ')) &&
        ((pcVar3 = param_2 + 0xc, param_2[0xc] != ' ' &&
         (pcVar3 = param_2 + 0xd, param_2[0xd] != ' ')))))) {
      pcVar3 = (char *)(param_2 + 0xe);
      if (param_2[0xe] != ' ') {
        pcVar3 = (char *)(param_2 + 0xf);
      }
    }
    param_2 = pcVar3;
    if (*(void **)(param_1 + 0x120) != (void *)0x0) {
      uVar2 = lift_icall((void *)(param_1 + 0x120), param_1,pcVar3);
      return uVar2;
    }
  }
  param0 = (FILE *)((*(unsigned char **)&PTR___sF_00bc25d0) + 0x130);
  fprintf(param0,"libpng warning: %s",param_2);
  uVar1 = (decltype(uVar1))fputc(10,param0);
  return (ulong)uVar1;
}

static lift_fn_register lift_reg_lift_c_png_warning_858280(0x858280UL, (void *)static_cast<ulong (*)(long, char *)>(&lift_c_png_warning));
