#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionFunc @ 0x4abab4

/* FLabel_setPositionFunc(float, float, bool) */

void __thiscall FLabel_setPositionFunc(FLabel *self,float param_1,float param_2,bool param_3)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  CHAR_DATA *this_00;
  char cVar4;
  long lVar5;
  long lVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float local_9c;
  
  if (((param_3) || (*(float *)(((unsigned char *)self) + 0x58) != param_1)) || (*(float *)(((unsigned char *)self) + 0x5c) != param_2)) {
    fVar15 = *(float *)(((unsigned char *)self) + 0x4c);
    fVar10 = *(float *)(((unsigned char *)self) + 0x50);
    fVar13 = *(float *)(((unsigned char *)self) + 0x40);
    fVar12 = *(float *)(((unsigned char *)self) + 0x48);
    *(float *)(((unsigned char *)self) + 0x58) = param_1;
    *(float *)(((unsigned char *)self) + 0x5c) = param_2;
    iVar3 = (int)((ulong)(*(long *)(((unsigned char *)self) + 8) - *(long *)self) >> 3);
    local_9c = 0.0;
    if (((unsigned char *)self)[0x88] < 3) {
      uVar1 = (ulong)(iVar3 - 1);
      lVar5 = -1;
      iVar3 = -1;
      cVar4 = '\x02';
    }
    else {
      cVar4 = (unsigned)(((unsigned char *)self)[0x88] - 6) < 3;  // hand fix: unsigned compare (types 6-8 centre); the signed form made left types 3-5 centred too
      if ((bool)cVar4) {
        local_9c = (float)FLabel_calcStringWidth(self);
        local_9c = local_9c * 0.5;
      }
      uVar1 = 0;
      lVar5 = 1;
    }
    fVar17 = 0.0;
    fVar14 = 0.0;
    if ((int)uVar1 != iVar3) {
      lVar6 = 0;
      uVar2 = 0;
      fVar11 = 0.0;
      fVar16 = 0.0;
      fVar14 = 0.0;
      fVar17 = 0.0;
      do {
        this_00 = *(CHAR_DATA **)
                   (*(long *)((unsigned char *)self) + (-(uVar1 >> 0x1f) & 0xfffffff800000000 | uVar1 << 3) + lVar6 * 8
                   );
        if (this_00 != (CHAR_DATA *)0x0) {
          if (**(int **)this_00 == 10) {
            uVar2 = 0;
            fVar17 = fVar17 + 1.0;
            fVar16 = fVar13 * fVar15 + fVar16;
            fVar11 = 0.0;
          }
          else {
            fVar7 = (float)FontCharManager_CHAR_DATA_getExW(this_00);
            if (((unsigned char *)self)[0x84] == (unsigned char)0x0) {
              fVar8 = 0.0;
            }
            else {
              fVar8 = (float)FontCharManager_CHAR_DATA_getExPreOfsX(this_00,uVar2,((unsigned char *)self)[0x84] == (unsigned char)0x2);
            }
            fVar8 = fVar10 * fVar12 * fVar8;
            if (cVar4 == '\x02') {
              fVar11 = fVar11 + 0.0;
              fVar9 = param_1 - fVar11;
            }
            else {
              fVar11 = fVar11 + fVar8;
              fVar8 = 0.0;
              if (cVar4 == '\x01') {
                fVar9 = (fVar11 + param_1) - local_9c;
              }
              else if (cVar4 == '\0') {
                fVar9 = fVar11 + param_1;
              }
              else {
                fVar9 = param_1;
              }
            }
            FontCharManager_CHAR_DATA_setPosition(this_00,fVar9,fVar16 + param_2);
            fVar7 = fVar7 + fVar11;
            uVar2 = *(uint *)(((unsigned char *)this_00) + 0x60);
            fVar11 = fVar7;
            if (fVar7 <= fVar14) {
              fVar11 = fVar14;
            }
            fVar14 = fVar11;
            fVar11 = fVar8 + fVar7 + fVar10 * fVar12 * *(float *)(((unsigned char *)self) + 0x44);
          }
        }
        lVar6 = lVar6 + lVar5;
      } while (iVar3 - (int)uVar1 != (int)lVar6);
    }
    *(float *)(((unsigned char *)self) + 0x60) = fVar14;
    *(float *)(((unsigned char *)self) + 100) = fVar13 * fVar15 * (fVar17 + 1.0);
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setPositionFunc(0x3abab4UL, (void *)static_cast<void (*)(FLabel *, float, float, bool)>(&FLabel_setPositionFunc));
