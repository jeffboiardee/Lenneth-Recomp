#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00423938(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8);
// GetSaveDataHead @ 0x42381c

/* CVPDataBase_GetSaveDataHead(int) */

unsigned long __thiscall CVPDataBase_GetSaveDataHead(CVPDataBase *self,int param_1)

{
  long lVar1;
  char *pcVar2;
  long lVar3;
  undefined1 auStack_138 [256];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (param_1 < -0x65) {
    if (param_1 == -999) {
      lVar3 = *(long *)(((unsigned char *)self) + 0x9b8) + 0x528;
      goto LAB_00423908;
    }
    if (param_1 != -0x66) {
LAB_00423880:
      if ((param_1 < 0) || (((unsigned char *)self)[(long)param_1 + 0x9c8] == (unsigned char)0x0)) {
        lVar3 = 0;
      }
      else {
        lVar3 = *(long *)(((unsigned char *)self) + 0x9b8) + (long)param_1 * 0xdc;
      }
      goto LAB_00423908;
    }
    pcVar2 = (char *)("cg/ski03a.dat");
  }
  else if (param_1 == -0x65) {
    pcVar2 = (char *)("cg/ski02a.dat");
  }
  else {
    if (param_1 != -100) goto LAB_00423880;
    pcVar2 = (char *)("cg/ski01a.dat");
  }
  FUN_00423938(auStack_138,param_1,pcVar2);
  fine_lib_Lib_FileManager_loadBinary(*(long *)(((unsigned char *)self) + 0x9b8) + 0x370,auStack_138,2);
  lVar3 = *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x9b8) + 0x38a) = *(undefined1 *)(lVar3 + 0x122e);
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x9b8) + 0x38b) = *(undefined1 *)(lVar3 + 0x122f);
  lVar3 = *(long *)(((unsigned char *)self) + 0x9b8) + 0x370;
LAB_00423908:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return lVar3;
}


static lift_fn_register lift_reg_CVPDataBase_GetSaveDataHead(0x32381cUL, (void *)static_cast<unsigned long (*)(CVPDataBase *, int)>(&CVPDataBase_GetSaveDataHead));
