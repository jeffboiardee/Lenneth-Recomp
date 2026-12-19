#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindCPKFiles @ 0x402fb0

/* fine_lib_Lib_CPKManager_bindCPKFiles(int, lift_string const&) */

void __thiscall
fine_lib_Lib_CPKManager_bindCPKFiles(Lib_CPKManager *self,int param_1,void *param_2)

{
  Lib_CPKManager *pLVar1;
  int iVar2;
  void *pvVar3;
  void *pbVar4;
  
  pLVar1 = (Lib_CPKManager *)(((unsigned char *)self) + (long)param_1 * 0x10);
  if (*(long *)pLVar1 == 0) {
    criFsBinder_Create(pLVar1);
    pbVar4 = (void *)(*(void **)((char *)param_2 + 0x10));
    if (((byte)*(byte *)param_2 & 1) == 0) {
      pbVar4 = (void *)((char *)param_2 + 1);
    }
    criFsBinder_GetWorkSizeForBindCpk(*(undefined8 *)pLVar1,pbVar4,((unsigned char *)self) + 0x70);
    iVar2 = *(int *)(((unsigned char *)self) + 0x70);
    pvVar3 = malloc((long)iVar2);
    *(void **)(((unsigned char *)self) + 0x78) = pvVar3;
    pbVar4 = (void *)(*(void **)((char *)param_2 + 0x10));
    if (((byte)*(byte *)param_2 & 1) == 0) {
      pbVar4 = (void *)((char *)param_2 + 1);
    }
    criFsBinder_AnalyzeWorkSizeForBindCpk(*(undefined8 *)pLVar1,pbVar4,pvVar3,iVar2,((unsigned char *)self) + 0x74);
    free(*(void **)(((unsigned char *)self) + 0x78));
    iVar2 = *(int *)(((unsigned char *)self) + 0x74);
    *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
    pvVar3 = malloc((long)iVar2);
    *(void **)(((unsigned char *)self) + (long)param_1 * 0x10 + 8) = pvVar3;
    pbVar4 = (void *)(*(void **)((char *)param_2 + 0x10));
    if (((byte)*(byte *)param_2 & 1) == 0) {
      pbVar4 = (void *)((char *)param_2 + 1);
    }
    criFsBinder_BindCpk(*(undefined8 *)pLVar1,0,pbVar4,pvVar3,iVar2,((unsigned char *)self) + 0x80);
    pLVar1 = (Lib_CPKManager *)(((unsigned char *)self) + 0x60);
    criFsBinder_GetStatus(*(undefined4 *)(((unsigned char *)self) + 0x80),pLVar1);
    iVar2 = *(int *)(((unsigned char *)self) + 0x60);
    while (iVar2 != 2) {
      criFs_ExecuteMain();
      criFsBinder_GetStatus(*(undefined4 *)(((unsigned char *)self) + 0x80),pLVar1);
      iVar2 = *(int *)pLVar1;
    }
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CPKManager_bindCPKFiles(0x302fb0UL, (void *)static_cast<void (*)(Lib_CPKManager *, int, void *)>(&fine_lib_Lib_CPKManager_bindCPKFiles));
