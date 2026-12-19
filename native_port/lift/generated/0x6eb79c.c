#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleDataLoad @ 0x6eb79c

/* Title_TitleDataLoad() */

void __thiscall Title_TitleDataLoad(Title *self)

{
  short sVar1;
  long lVar2;
  undefined8 *puVar3;
  undefined4 *puVar4;
  undefined *puVar5;
  undefined4 uVar6;
  void **ppvVar7;
  uint *__ptr;
  undefined8 uVar8;
  int *piVar9;
  undefined8 *puVar10;
  COMPHEADER *pCVar11;
  int iVar12;
  undefined8 local_70;
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  local_70 = (decltype(local_70))lift_load(&DAT_00a1aba0, 0, 8);
  XpPs1VRam_clearImage((PS1_RECT *)&local_70,'\0','\0','\0');
  puVar10 = (undefined8 *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  ppvVar7 = *(void ***)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  piVar9 = (int *)(*ppvVar7);
  if (piVar9 == (int *)0x0) {
    CCD_OpenReadMalloc(ppvVar7,6);
    ppvVar7 = (void **)*puVar10;
    piVar9 = (int *)(*ppvVar7);
    iVar12 = *piVar9;
    puVar3 = (undefined8 *)lift_load(&PTR_pMessageHead_00bc1518, 0, 8);
    puVar4 = (undefined4 *)lift_load(&PTR_RealSESize_00bc1e10, 0, 8);
    puVar5 = (decltype(puVar5))lift_load(&PTR_pRealSE_00bc1f58, 0, 8);
  }
  else {
    iVar12 = *piVar9;
    puVar3 = (undefined8 *)lift_load(&PTR_pMessageHead_00bc1518, 0, 8);
    puVar4 = (undefined4 *)lift_load(&PTR_RealSESize_00bc1e10, 0, 8);
    puVar5 = (decltype(puVar5))lift_load(&PTR_pRealSE_00bc1f58, 0, 8);
  }
  if (iVar12 == 0) {
    piVar9 = (int *)0x0;
  }
  else {
    piVar9 = (int *)((long)piVar9 + (ulong)*(uint *)((long)piVar9 + (ulong)(uint)piVar9[1]));
  }
  iVar12 = *piVar9;
  *(uint64_t *)&PTR_pMessageHead_00bc1518 = (uint64_t)((undefined *)puVar3);
  *(uint64_t *)&PTR_RealSESize_00bc1e10 = (uint64_t)((undefined *)puVar4);
  *(uint64_t *)&PTR_pRealSE_00bc1f58 = (uint64_t)(puVar5);
  if (0 < iVar12) {
    pCVar11 = (COMPHEADER *)((long)piVar9 + (long)piVar9[1]);
    do {
      switch(piVar9[2]) {
      case 3:
        __ptr = (uint *)CDecompress_allocAndDecodeN(pCVar11,(ulong *)0x0,0);
        if (__ptr != (uint *)0x0) {
          Field_LoadTIM(__ptr,true);
        }
        xpLibgpu_DrawSync(0);
        free(__ptr);
        break;
      case 4:
        uVar8 = (decltype(uVar8))CDecompress_allocAndDecodeN(pCVar11,(ulong *)0x0,0);
        *puVar3 = (undefined8)(uVar8);
        break;
      case 0xc:
        sVar1 = *(short *)(((unsigned char *)pCVar11) + 10);
        *(undefined2 *)(((unsigned char *)pCVar11) + 10) = 1;
        *(short *)(((unsigned char *)pCVar11) + 8) = *(short *)(((unsigned char *)pCVar11) + 8) * sVar1;
        XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)pCVar11) + 4),(uint *)(((unsigned char *)pCVar11) + 0xc));
        break;
      case 0x17:
        uVar6 = (decltype(uVar6))Lib_CPKManager_loadFileID(0,0xdc8,(void **)puVar5);
        *puVar4 = uVar6;
      }
      iVar12 = iVar12 + -1;
      pCVar11 = (COMPHEADER *)(((unsigned char *)pCVar11) + piVar9[3]);
      piVar9 = (int *)(piVar9 + 2);
    } while (iVar12 != 0);
    ppvVar7 = *(void ***)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
    puVar10 = (undefined8 *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8);
  }
  free(*ppvVar7);
  *(undefined8 *)*puVar10 = 0;
  if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_TitleDataLoad(0x5eb79cUL, (void *)static_cast<void (*)(Title *)>(&Title_TitleDataLoad));
