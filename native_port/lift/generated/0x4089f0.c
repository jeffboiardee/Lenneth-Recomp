#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateFrame @ 0x4089f0

/* ss_Player_updateFrame(float) */

void __thiscall ss_Player_updateFrame(Player *self,float param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  bool bVar5;
  long *plVar6;
  long lVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  float fVar11;
  float fVar12;
  Player *local_70;
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  if ((*(long *)(((unsigned char *)self) + 0x518) == 0) || (*(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8) == 0))
  goto LAB_00408af4;
  lVar7 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30);
  iVar1 = 0;
  if (*(int *)(((unsigned char *)self) + 0x17c0) != -1) {
    iVar1 = *(int *)(((unsigned char *)self) + 0x17c0);
  }
  iVar2 = (int)*(short *)(lVar7 + 0x14);
  if (*(int *)(((unsigned char *)self) + 0x17c4) != -1) {
    iVar2 = *(int *)(((unsigned char *)self) + 0x17c4);
  }
  if (((((unsigned char *)self)[0x554] != (unsigned char)0x0) && (((unsigned char *)self)[0x555] == (unsigned char)0x0)) &&
     ((*(int *)(((unsigned char *)self) + 0x54c) == 0 || (*(int *)(((unsigned char *)self) + 0x550) < *(int *)(((unsigned char *)self) + 0x54c))))) {
    fVar11 = param_1;
    if (((unsigned char *)self)[0x540] == (unsigned char)0x0) {
      lVar7 = (decltype(lVar7))cocos2d_Director_getInstance();
      fVar11 = *(float *)(lVar7 + 0x100);
      lVar7 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30);
    }
    fVar12 = *(float *)(((unsigned char *)self) + 0x548);
    fVar11 = *(float *)(((unsigned char *)self) + 0x544) +
             fVar12 * (fVar11 / (1.0 / (float)(int)*(short *)(lVar7 + 0x16)));
    iVar9 = (int)fVar11;
    iVar8 = (int)*(float *)(((unsigned char *)self) + 0x544);
    if (((unsigned char *)self)[0x556] != (unsigned char)0x0) {
      ss_Player_checkUserData(self,iVar8);
      fVar12 = *(float *)(((unsigned char *)self) + 0x548);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x556) = 0x0;
    }
    if (0.0 <= fVar12) {
      if (iVar9 != iVar8) {
        iVar10 = iVar8 - iVar9;
        do {
          iVar3 = iVar8 + 1;
          if (iVar2 <= iVar8 + 1) {
            iVar3 = *(int *)(((unsigned char *)self) + 0x550);
            *(int *)(((unsigned char *)self) + 0x550) = iVar3 + 1;
            if ((*(int *)(((unsigned char *)self) + 0x54c) != 0) && (*(int *)(((unsigned char *)self) + 0x54c) <= iVar3 + 1))
            goto LAB_00408c7c;
            *(int *)(((unsigned char *)self) + 0x17c8) = *(int *)(((unsigned char *)self) + 0x17c8) + 1;
            iVar3 = iVar1;
          }
          iVar8 = iVar3;
          ss_Player_checkUserData(self,iVar8);
          bVar5 = iVar10 != -1;
          iVar10 = iVar10 + 1;
        } while (bVar5);
        bVar5 = false;
        goto LAB_00408c94;
      }
    }
    else if (iVar8 != iVar9) {
      iVar10 = iVar9 - iVar8;
      do {
        if (iVar8 <= iVar1) {
          iVar3 = *(int *)(((unsigned char *)self) + 0x550);
          *(int *)(((unsigned char *)self) + 0x550) = iVar3 + 1;
          if ((*(int *)(((unsigned char *)self) + 0x54c) != 0) && (*(int *)(((unsigned char *)self) + 0x54c) <= iVar3 + 1))
          goto LAB_00408c7c;
          *(int *)(((unsigned char *)self) + 0x17c8) = *(int *)(((unsigned char *)self) + 0x17c8) + 1;
          iVar8 = iVar2;
        }
        iVar8 = iVar8 + -1;
        ss_Player_checkUserData(self,iVar8);
        bVar5 = iVar10 != -1;
        iVar10 = iVar10 + 1;
      } while (bVar5);
    }
    bVar5 = false;
    goto LAB_00408c94;
  }
  ss_Player_checkUserData(self,(int)*(float *)(((unsigned char *)self) + 0x544));
  fVar11 = *(float *)(((unsigned char *)self) + 0x544);
  bVar5 = false;
LAB_00408a84:
  ss_Player_setFrame(self,(int)fVar11,param_1);
  if (*(long *)(((unsigned char *)self) + 0x17b0) != 0) {
    fVar11 = *(float *)(((unsigned char *)self) + 0x17b8);
    *(float *)(((unsigned char *)self) + 0x17b8) = fVar11 + param_1;
    if (*(float *)(((unsigned char *)self) + 0x17bc) <= fVar11 + param_1) {
      *(float *)(((unsigned char *)self) + 0x17b8) = *(float *)(((unsigned char *)self) + 0x17bc);
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x270), self,*(long *)(((unsigned char *)self) + 0x17b0),1);
      *(undefined8 *)(((unsigned char *)self) + 0x17b0) = 0;
    }
  }
  if (bVar5) {
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x1860));
    *(unsigned char *)((char *)((unsigned char *)self) + 0x554) = 0x0;
    if (plVar6 != (long *)0x0) {
      local_70 = (Player *)(self);
      lift_icall((void *)(*plVar6 + 0x30), plVar6,&local_70);
    }
  }
LAB_00408af4:
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
LAB_00408c7c:
  bVar5 = true;
LAB_00408c94:
  fVar11 = (fVar11 - (float)iVar9) + (float)iVar8;
  *(float *)(((unsigned char *)self) + 0x544) = fVar11;
  goto LAB_00408a84;
}


static lift_fn_register lift_reg_ss_Player_updateFrame(0x3089f0UL, (void *)static_cast<void (*)(Player *, float)>(&ss_Player_updateFrame));
