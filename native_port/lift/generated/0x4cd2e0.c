#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPosition @ 0x4cd2e0

/* FontCharManager_CHAR_DATA_setPosition(float, float) */

void __thiscall FontCharManager_CHAR_DATA_setPosition(CHAR_DATA *self,float param_1,float param_2)

{
  ushort uVar1;
  long lVar2;
  ulong uVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  if ((((*(float *)(((unsigned char *)self) + 0xa4) != param_1) || (*(float *)(((unsigned char *)self) + 0xa8) != param_2)) ||
      ((*(unsigned char *)lift_load(&PTR_s_ini_00bc31c8, 0, 8)) != '\0' || ((unsigned char *)self)[0xbc] != (unsigned char)0x0)) &&
     (*(long *)(((unsigned char *)self) + 0x10) != 0)) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0xbc) = 0x0;
    *(float *)(((unsigned char *)self) + 0xa4) = param_1;
    *(float *)(((unsigned char *)self) + 0xa8) = param_2;
    lVar2 = FontCharResource_getChFontTableInfo(*(uint *)(((unsigned char *)self) + 0xb4));
    uVar1 = *(ushort *)(lVar2 + 0x12);
    fVar6 = *(float *)(((unsigned char *)self) + 0x88);
    if (uVar1 == 0) {
      uVar1 = *(ushort *)(lVar2 + 0xe);
    }
    if (*(float *)(((unsigned char *)self) + 0xb0) <= 0.0) {
      fVar8 = (*(float *)(((unsigned char *)self) + 0x8c) - (float)uVar1) + *(float *)(((unsigned char *)self) + 0x84);
    }
    else if (1.0 <= *(float *)(((unsigned char *)self) + 0xb0)) {
      fVar8 = *(float *)(((unsigned char *)self) + 0x8c);
    }
    else {
      fVar8 = (*(float *)(((unsigned char *)self) + 0x8c) + *(float *)(((unsigned char *)self) + 0x84) * 0.5) - (float)uVar1 * 0.5;
    }
    uVar3 = FontCharResource_isFontTypeGenTool(*(uint *)(((unsigned char *)self) + 0xb4));
    fVar5 = fVar8 + -2.0;
    if ((uVar3 & 1) == 0) {
      fVar5 = fVar8;
    }
    fVar9 = fVar5 * *(float *)(((unsigned char *)self) + 0x6c) * *(float *)(((unsigned char *)self) + 0x74) + param_2;
    fVar8 = fVar6 * *(float *)(((unsigned char *)self) + 0x68) * *(float *)(((unsigned char *)self) + 0x70) + param_1;
    fVar5 = 719.0 - fVar9;
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x10) + 0xb8), *(long **)(((unsigned char *)self) + 0x10), fVar8,fVar5);
    fVar6 = *(float *)(((unsigned char *)self) + 0x94);
    fVar10 = 0.0;
    if (fVar6 == 0.0) {
      fVar7 = 0.0;
    }
    else {
      fVar7 = 0.0;
      if (*(long **)(((unsigned char *)self) + 0x20) != (long *)0x0) {
        fVar4 = *(float *)(((unsigned char *)self) + 0x6c);
        fVar7 = *(float *)(((unsigned char *)self) + 0x74);
        fVar10 = fVar6 * *(float *)(((unsigned char *)self) + 0x68) * *(float *)(((unsigned char *)self) + 0x70);
        lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x20) + 0xb8), *(long **)(((unsigned char *)self) + 0x20), fVar8 - fVar10,fVar5);
        if (*(long **)(((unsigned char *)self) + 0x28) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x28) + 0xb8), *(long **)(((unsigned char *)self) + 0x28), fVar8 + fVar10,fVar5);
        }
        fVar7 = fVar6 * fVar4 * fVar7;
        if (*(long **)(((unsigned char *)self) + 0x30) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x30) + 0xb8), *(long **)(((unsigned char *)self) + 0x30), fVar8,(fVar7 - fVar9) + 719.0);
        }
        if (*(long **)(((unsigned char *)self) + 0x38) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x38) + 0xb8), *(long **)(((unsigned char *)self) + 0x38), fVar8,719.0 - (fVar9 + fVar7));
        }
        fVar5 = fVar7 * 0.75 - fVar9;
        fVar6 = fVar8 - fVar10 * 0.75;
        if (*(long **)(((unsigned char *)self) + 0x40) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x40) + 0xb8), *(long **)(((unsigned char *)self) + 0x40), fVar6,fVar5 + 719.0);
        }
        fVar4 = fVar8 + fVar10 * 0.75;
        if (*(long **)(((unsigned char *)self) + 0x48) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x48) + 0xb8), *(long **)(((unsigned char *)self) + 0x48), fVar4,fVar5 + 719.0);
        }
        fVar5 = fVar9 + fVar7 * 0.75;
        if (*(long **)(((unsigned char *)self) + 0x50) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x50) + 0xb8), *(long **)(((unsigned char *)self) + 0x50), fVar6,719.0 - fVar5);
        }
        if (*(long **)(((unsigned char *)self) + 0x58) != (long *)0x0) {
          lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x58) + 0xb8), *(long **)(((unsigned char *)self) + 0x58), fVar4,719.0 - fVar5);
        }
      }
    }
    fVar6 = *(float *)(((unsigned char *)self) + 0x90);
    if ((fVar6 != 0.0) && (*(long **)(((unsigned char *)self) + 0x18) != (long *)0x0)) {
                    /* WARNING: Could not recover jumptable at 0x004cd5f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x18) + 0xb8), *(long **)(((unsigned char *)self) + 0x18), fVar8 + fVar10 + fVar6 * *(float *)(((unsigned char *)self) + 0x68),
                 719.0 - (fVar9 + fVar7 + fVar6 * *(float *)(((unsigned char *)self) + 0x6c)));
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setPosition(0x3cd2e0UL, (void *)static_cast<void (*)(CHAR_DATA *, float, float)>(&FontCharManager_CHAR_DATA_setPosition));
