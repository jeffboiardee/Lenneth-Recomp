#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_pCAL @ 0x96d728

void lift_c_png_set_pCAL(long param_1,long param_2,char *param_3,undefined4 param_4,undefined4 param_5,
                 uint param_6,uint param_7,char *param_8,long *param_9) LIFT_C_LABEL("png_set_pCAL");
void lift_c_png_set_pCAL(long param_1,long param_2,char *param_3,undefined4 param_4,undefined4 param_5,
                 uint param_6,uint param_7,char *param_8,long *param_9)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  size_t sVar4;
  void *pvVar5;
  undefined8 uVar6;
  ulong __n;
  long *plVar7;
  long lVar8;
  int iVar9;
  char *pcVar10;
  
  if ((((param_1 == 0) || (param_2 == 0)) || (param_3 == (char *)0x0)) ||
     ((param_8 == (char *)0x0 || ((bVar1 = 0 < (int)param_7, bVar1 && (param_9 == (long *)0x0))))))
  {
    return;
  }
  sVar3 = strlen(param_3);
  if (3 < param_6) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Invalid pCAL equation type");
  }
  if (0xff < param_7) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Invalid pCAL parameter count");
  }
  if (bVar1) {
    pcVar10 = (char *)*param_9;
    if (pcVar10 != (char *)0x0) {
      iVar9 = 0;
      plVar7 = (long *)(param_9);
      do {
        plVar7 = (long *)(plVar7 + 1);
        sVar4 = strlen(pcVar10);
        iVar2 = png_check_fp_string(pcVar10,sVar4);
        if (iVar2 == 0) break;
        iVar9 = iVar9 + 1;
        if ((int)param_7 <= iVar9) goto LAB_0096d810;
        pcVar10 = (char *)*plVar7;
      } while (pcVar10 != (char *)0x0);
    }
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Invalid format for pCAL parameter");
  }
LAB_0096d810:
  pvVar5 = (void *)png_malloc_warn(param_1,sVar3 + 1);
  *(void **)(param_2 + 0xf8) = pvVar5;
  if (pvVar5 == (void *)0x0) {
    pcVar10 = (char *)("Insufficient memory for pCAL purpose");
  }
  else {
    memcpy(pvVar5,param_3,sVar3 + 1);
    *(char *)(param_2 + 0x118) = (char)param_6;
    *(undefined4 *)(param_2 + 0x100) = param_4;
    *(undefined4 *)(param_2 + 0x104) = param_5;
    *(char *)(param_2 + 0x119) = (char)param_7;
    sVar3 = strlen(param_8);
    pvVar5 = (void *)png_malloc_warn(param_1,sVar3 + 1);
    *(void **)(param_2 + 0x108) = pvVar5;
    if (pvVar5 == (void *)0x0) {
      pcVar10 = (char *)("Insufficient memory for pCAL units");
    }
    else {
      memcpy(pvVar5,param_8,sVar3 + 1);
      __n = -(ulong)(param_7 + 1 >> 0x1f) & 0xfffffff800000000 | (ulong)(param_7 + 1) << 3;
      pvVar5 = (void *)png_malloc_warn(param_1,__n);
      *(void **)(param_2 + 0x110) = pvVar5;
      if (pvVar5 == (void *)0x0) {
        pcVar10 = (char *)("Insufficient memory for pCAL params");
      }
      else {
        memset(pvVar5,0,__n);
        if (!bVar1) {
LAB_0096d928:
          *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x400;
          *(uint *)(param_2 + 0x11c) = *(uint *)(param_2 + 0x11c) | 0x80;
          return;
        }
        lVar8 = 0;
        while( true ) {
          sVar3 = strlen((char *)param_9[lVar8]);
          uVar6 = (decltype(uVar6))png_malloc_warn(param_1,sVar3 + 1);
          *(undefined8 *)((long)pvVar5 + lVar8 * 8) = uVar6;
          pvVar5 = *(void **)(*(long *)(param_2 + 0x110) + lVar8 * 8);
          if (pvVar5 == (void *)0x0) break;
          plVar7 = (long *)(param_9 + lVar8);
          lVar8 = lVar8 + 1;
          memcpy(pvVar5,(void *)*plVar7,sVar3 + 1);
          if ((int)param_7 <= (int)lVar8) goto LAB_0096d928;
          pvVar5 = *(void **)(param_2 + 0x110);
        }
        pcVar10 = (char *)("Insufficient memory for pCAL parameter");
      }
    }
  }
  png_warning(param_1,pcVar10);
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_pCAL_86d728(0x86d728UL, (void *)static_cast<void (*)(long, long, char *, undefined4, undefined4, uint, uint, char *, long *)>(&lift_c_png_set_pCAL));
