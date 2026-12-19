#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x3e4028

/* CSprSSBP_Action() */

void __thiscall CSprSSBP_Action(CSprSSBP *self)

{
  StInfoSSAE *this_00;
  long lVar1;
  long lVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  
  lVar8 = 0;
  lVar9 = 0x94;
  do {
    lVar10 = *(long *)self;
    this_00 = (StInfoSSAE *)(lVar10 + lVar8);
    if ((((unsigned char *)this_00)[4] != (unsigned char)0x0) && (((unsigned char *)self)[0x91] != (unsigned char)0x0)) {
      lVar1 = lVar10 + lVar8;
      if (*(char *)(lVar1 + 0x30d8) == '\0') {
        iVar3 = *(int *)(lVar1 + 0x94);
        uVar5 = (uint)*(float *)(lVar1 + 0x98);
        if (*(char *)(lVar1 + 0xa3) == '\0') {
          if (*(char *)(lVar1 + 0xa2) == '\0') {
            uVar7 = uVar5;
            if ((int)(iVar3 - 1U) <= (int)uVar5) {
              *(undefined1 *)(lVar10 + lVar8 + 0xa0) = 0;
              uVar7 = iVar3 - 1U;
            }
            goto LAB_003e40dc;
          }
          iVar6 = iVar3 + uVar5;
LAB_003e40d4:
          iVar4 = 0;
          if (iVar3 != 0) {
            iVar4 = iVar6 / iVar3;
          }
          uVar7 = iVar6 - iVar4 * iVar3;
        }
        else {
          if (*(char *)(lVar1 + 0xa2) != '\0') {
            iVar6 = 0;
            if (iVar3 != 0) {
              iVar6 = (int)uVar5 / iVar3;
            }
            iVar6 = ~(uVar5 - iVar6 * iVar3) + iVar3 * 2;
            goto LAB_003e40d4;
          }
          uVar7 = iVar3 + ~uVar5;
          if ((int)(iVar3 + ~uVar5) < 0) {
            lVar2 = lVar10 + lVar8;
            if (*(char *)(lVar2 + 0x1c) == '\0') {
LAB_003e4168:
              *(undefined1 *)(lVar2 + 0xa0) = 0;
              uVar7 = 0;
            }
            else {
              uVar7 = 0;
              if (*(char *)(lVar2 + 0xa0) != '\0') {
                iVar3 = *(int *)(lVar10 + lVar8 + 0x24);
                if (*(int *)(lVar10 + lVar8 + 0x38) != iVar3) {
                  StInfoSSAE_setAnimeInfo(this_00,iVar3);
                  goto LAB_003e4168;
                }
                uVar7 = 0;
              }
            }
          }
        }
LAB_003e40dc:
        *(uint *)(lVar10 + lVar8 + 0x9c) = uVar7;
        StInfoSSAE_Action(this_00);
        if (*(char *)(lVar10 + lVar8 + 0xa0) != '\0') {
          *(float *)(lVar1 + 0x98) = *(float *)(lVar1 + 0x98) + 0.5;
        }
      }
      else {
        StInfoSSAE_Clean(this_00);
      }
    }
    lVar9 = lVar9 + -1;
    lVar8 = lVar8 + 0x3138;
    if (lVar9 == 0) {
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CSprSSBP_Action(0x2e4028UL, (void *)static_cast<void (*)(CSprSSBP *)>(&CSprSSBP_Action));
