#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsMovieCollectionRate100 @ 0x4253f4

/* CVPDataBase_IsMovieCollectionRate100() */

bool CVPDataBase_IsMovieCollectionRate100(void)

{
  undefined *puVar1;
  undefined *puVar2;
  CVPDataBase *self;
  uint uVar3;
  StSaveData *this_00;
  uint uVar4;
  uint uVar5;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  uVar5 = 0;
  uVar4 = 0;
  if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) != 0) goto LAB_00425458;
LAB_0042546c:
  self = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00425478 to 0042547b has its CatchHandler @ 004254c8 */
  CVPDataBase_CVPDataBase(self);
  *(CVPDataBase **)puVar1 = self;
  this_00 = (StSaveData *)(*(StSaveData **)puVar2);
  if (this_00 != (StSaveData *)0x0) goto LAB_00425460;
LAB_00425488:
  this_00 = (StSaveData *)(lift_new(0x594));
  CVPSystemData_StSaveData_StSaveData(this_00);
  *(StSaveData **)puVar2 = this_00;
  if (-1 < (char)((unsigned char *)this_00)[0x20]) goto LAB_00425430;
  do {
    uVar3 = 1;
    while( true ) {
      uVar5 = uVar5 + 1;
      uVar4 = uVar4 + uVar3;
      if (uVar5 == 0xc) {
        return 0xb < uVar4;
      }
      if (*(long *)puVar1 == 0) goto LAB_0042546c;
LAB_00425458:
      this_00 = (StSaveData *)(*(StSaveData **)puVar2);
      if (this_00 == (StSaveData *)0x0) goto LAB_00425488;
LAB_00425460:
      if ((char)((unsigned char *)this_00)[0x20] < '\0') break;
LAB_00425430:
      uVar3 = (uint)((1 << (ulong)(uVar5 & 0x1f) & (int)*(short *)(((unsigned char *)this_00) + 0xfc)) != 0);
    }
  } while( true );
}


static lift_fn_register lift_reg_CVPDataBase_IsMovieCollectionRate100(0x3253f4UL, (void *)static_cast<bool (*)()>(&CVPDataBase_IsMovieCollectionRate100));
