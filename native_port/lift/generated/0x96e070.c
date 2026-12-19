#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_text_2 @ 0x96e070

undefined8 lift_c_png_set_text_2(long param_1,long param_2,int *param_3,int param_4) LIFT_C_LABEL("png_set_text_2");
undefined8 lift_c_png_set_text_2(long param_1,long param_2,int *param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  size_t sVar3;
  size_t __n;
  char *pcVar4;
  size_t __n_00;
  void *pvVar5;
  undefined8 uVar6;
  size_t __n_01;
  long lVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  
  if ((((param_1 == 0) || (param_2 == 0)) || (param_4 < 1)) || (param_3 == (int *)0x0)) {
LAB_0096e238:
    uVar6 = 0;
  }
  else {
    iVar10 = *(int *)(param_2 + 0x94);
    if (param_4 <= *(int *)(param_2 + 0x98) - iVar10) {
      lVar7 = *(long *)(param_2 + 0xa0);
LAB_0096e0cc:
      iVar8 = 0;
      do {
        if (*(char **)(param_3 + 2) != (char *)0x0) {
          iVar2 = *param_3;
          if (iVar2 + 1U < 4) {
            piVar1 = (int *)(lVar7 + (long)iVar10 * 0x38);
            sVar3 = strlen(*(char **)(param_3 + 2));
            if (iVar2 < 1) {
              pcVar4 = (char *)(*(char **)(param_3 + 4));
              if ((pcVar4 != (char *)0x0) && (*pcVar4 != '\0')) {
                __n_00 = 0;
                __n = 0;
                goto LAB_0096e2c4;
              }
              __n_00 = 0;
              *piVar1 = -1;
              __n = 0;
LAB_0096e154:
              __n_01 = 0;
              pvVar5 = (void *)png_malloc_base(param_1,sVar3 + 4 + __n + __n_00);
              *(void **)(piVar1 + 2) = pvVar5;
            }
            else {
              if (*(char **)(param_3 + 10) == (char *)0x0) {
                pcVar4 = (char *)(*(char **)(param_3 + 0xc));
                __n = 0;
                if (pcVar4 == (char *)0x0) goto LAB_0096e35c;
LAB_0096e130:
                __n_00 = strlen(pcVar4);
              }
              else {
                __n = strlen(*(char **)(param_3 + 10));
                pcVar4 = (char *)(*(char **)(param_3 + 0xc));
                if (pcVar4 != (char *)0x0) goto LAB_0096e130;
LAB_0096e35c:
                __n_00 = 0;
              }
              pcVar4 = (char *)(*(char **)(param_3 + 4));
              if ((pcVar4 == (char *)0x0) || (*pcVar4 == '\0')) {
                *piVar1 = 1;
                goto LAB_0096e154;
              }
LAB_0096e2c4:
              __n_01 = strlen(pcVar4);
              *piVar1 = iVar2;
              pvVar5 = (void *)png_malloc_base(param_1,sVar3 + 4 + __n_01 + __n + __n_00);
              *(void **)(piVar1 + 2) = pvVar5;
            }
            if (pvVar5 == (void *)0x0) {
              png_chunk_report(param_1,"text chunk: out of memory",1);
              return 1;
            }
            memcpy(pvVar5,*(void **)(param_3 + 2),sVar3);
            *(undefined1 *)(*(long *)(piVar1 + 2) + sVar3) = 0;
            if (*param_3 < 1) {
              pvVar5 = (void *)(*(long *)(piVar1 + 2) + sVar3 + 1);
              piVar1[10] = 0;
              piVar1[0xb] = 0;
              piVar1[0xc] = 0;
              piVar1[0xd] = 0;
              *(void **)(piVar1 + 4) = pvVar5;
            }
            else {
              pvVar5 = (void *)(*(long *)(piVar1 + 2) + sVar3 + 1);
              *(void **)(piVar1 + 10) = pvVar5;
              memcpy(pvVar5,*(void **)(param_3 + 10),__n);
              *(undefined1 *)(*(long *)(piVar1 + 10) + __n) = 0;
              pvVar5 = (void *)(*(long *)(piVar1 + 10) + __n + 1);
              *(void **)(piVar1 + 0xc) = pvVar5;
              memcpy(pvVar5,*(void **)(param_3 + 0xc),__n_00);
              *(undefined1 *)(*(long *)(piVar1 + 0xc) + __n_00) = 0;
              pvVar5 = (void *)(*(long *)(piVar1 + 0xc) + __n_00 + 1);
              *(void **)(piVar1 + 4) = pvVar5;
            }
            if (__n_01 != 0) {
              memcpy(pvVar5,*(void **)(param_3 + 4),__n_01);
              pvVar5 = *(void **)(piVar1 + 4);
            }
            *(undefined1 *)((long)pvVar5 + __n_01) = 0;
            iVar10 = *(int *)(param_2 + 0x94);
            if (*piVar1 < 1) {
              sVar3 = 0;
            }
            else {
              sVar3 = __n_01;
              __n_01 = 0;
            }
            *(size_t *)(piVar1 + 6) = __n_01;
            *(size_t *)(piVar1 + 8) = sVar3;
            *(int *)(param_2 + 0x94) = iVar10 + 1;
          }
          else {
            png_chunk_report(param_1,"text compression mode is out of range",1);
          }
        }
        iVar8 = iVar8 + 1;
        param_3 = param_3 + 0xe;
        if (param_4 <= iVar8) goto LAB_0096e238;
        lVar7 = *(long *)(param_2 + 0xa0);
        iVar10 = *(int *)(param_2 + 0x94);
      } while( true );
    }
    uVar9 = 0x7fffffff;
    iVar8 = 0x7fffffff - iVar10;
    if (param_4 <= iVar8) {
      if (param_4 + iVar10 < 0x7ffffff7) {
        uVar9 = param_4 + iVar10 + 8U & 0xfffffff8;
        iVar8 = uVar9 - iVar10;
      }
      lVar7 = (decltype(lVar7))png_realloc_array(param_1,*(undefined8 *)(param_2 + 0xa0),iVar10,iVar8,0x38);
      if (lVar7 != 0) {
        png_free(param_1,*(undefined8 *)(param_2 + 0xa0));
        iVar10 = *(int *)(param_2 + 0x94);
        *(long *)(param_2 + 0xa0) = lVar7;
        *(uint *)(param_2 + 0x98) = uVar9;
        *(uint *)(param_2 + 0x11c) = *(uint *)(param_2 + 0x11c) | 0x4000;
        goto LAB_0096e0cc;
      }
    }
    png_chunk_report(param_1,"too many text chunks",1);
    uVar6 = 1;
  }
  return uVar6;
}

static lift_fn_register lift_reg_lift_c_png_set_text_2_86e070(0x86e070UL, (void *)static_cast<undefined8 (*)(long, long, int *, int)>(&lift_c_png_set_text_2));
