#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DecodeSub @ 0x4fec8c

/* CDecompress_DecodeSub(COMPHEADER const*, unsigned char*, int) */

unsigned long CDecompress_DecodeSub(COMPHEADER *param_1,uchar *param_2,int param_3)

{
  long lVar1;
  int iVar2;
  undefined8 uVar3;
  long local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  iVar2 = memcmp(param_1,&DAT_00a01da2,3);
  if (iVar2 != 0) goto switchD_004fed30_default;
  if (0 < param_3) {
    do {
      if (*(int *)(((unsigned char *)param_1) + 0xc) == 0) goto switchD_004fed30_default;
      param_3 = param_3 + -1;
      param_1 = (decltype(param_1))(((unsigned char *)param_1) + *(int *)(((unsigned char *)param_1) + 0xc));
    } while (param_3 != 0);
  }
  switch(((unsigned char *)param_1)[3]) {
  case (unsigned char)0x0:
    memcpy(param_2,((unsigned char *)param_1) + 0x10,(long)*(int *)(((unsigned char *)param_1) + 8));
    uVar3 = 1;
    break;
  case (unsigned char)0x1:
    CDecompress_DecodeLZOnly((uchar *)(((unsigned char *)param_1) + 0x10),param_2);
    uVar3 = 1;
    break;
  case (unsigned char)0x2:
    CDecompress_DecodeLZRun((uchar *)(((unsigned char *)param_1) + 0x10),param_2,*(int *)(((unsigned char *)param_1) + 8));
    uVar3 = 1;
    break;
  case (unsigned char)0x3:
    local_40 = (long)*(int *)(((unsigned char *)param_1) + 8);
    iVar2 = uncompress(param_2,&local_40,((unsigned char *)param_1) + 0x10,0x7fffffff);
    if (iVar2 == 0) {
      uVar3 = 1;
      break;
    }
  default:
switchD_004fed30_default:
    uVar3 = 0;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3;
}


static lift_fn_register lift_reg_CDecompress_DecodeSub(0x3fec8cUL, (void *)static_cast<unsigned long (*)(COMPHEADER *, uchar *, int)>(&CDecompress_DecodeSub));
