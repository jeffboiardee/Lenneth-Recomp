#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_format_number @ 0x958128

void lift_c_png_format_number(char *param_1,long param_2,int param_3,ulong param_4) LIFT_C_LABEL("png_format_number");
void lift_c_png_format_number(char *param_1,long param_2,int param_3,ulong param_4)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  ulong uVar4;
  int iVar5;
  
  pcVar2 = (char *)(param_2 + -1);
  *(undefined1 *)(param_2 + -1) = 0;
  if (pcVar2 <= param_1) {
    return;
  }
  bVar1 = false;
  iVar5 = 1;
  iVar3 = 0;
LAB_00958174:
  do {
    switch(param_3) {
    case 2:
      iVar5 = 2;
    case 1:
      pcVar2 = (char *)(pcVar2 + -1);
      uVar4 = param_4 / 10;
      *pcVar2 = "0123456789ABCDEF0123456789ABCDEF"[param_4 % 10 + 0x10];
      break;
    case 4:
      iVar5 = 2;
    case 3:
      pcVar2 = (char *)(pcVar2 + -1);
      uVar4 = param_4 >> 4;
      *pcVar2 = "0123456789ABCDEF0123456789ABCDEF"[(param_4 & 0xf) + 0x10];
      break;
    case 5:
      if ((bVar1) || (param_4 % 10 != 0)) {
        pcVar2 = (char *)(pcVar2 + -1);
        bVar1 = true;
        *pcVar2 = "0123456789ABCDEF0123456789ABCDEF"[param_4 % 10 + 0x10];
      }
      iVar5 = 5;
      uVar4 = param_4 / 10;
      break;
    default:
      uVar4 = 0;
    }
    iVar3 = iVar3 + 1;
    param_4 = uVar4;
    if ((param_3 == 5) && (iVar3 == 5)) {
      if (pcVar2 <= param_1) {
        return;
      }
      if (bVar1) {
        pcVar2[-1] = '.';
        pcVar2 = (char *)(pcVar2 + -1);
      }
      else {
        if (uVar4 != 0) {
          iVar3 = 5;
          goto LAB_00958174;
        }
        pcVar2[-1] = '0';
        iVar3 = 5;
        pcVar2 = (char *)(pcVar2 + -1);
      }
    }
    if (pcVar2 <= param_1) {
      return;
    }
    if ((iVar5 <= iVar3) && (uVar4 == 0)) {
      return;
    }
  } while( true );
}

static lift_fn_register lift_reg_lift_c_png_format_number_858128(0x858128UL, (void *)static_cast<void (*)(char *, long, int, ulong)>(&lift_c_png_format_number));
