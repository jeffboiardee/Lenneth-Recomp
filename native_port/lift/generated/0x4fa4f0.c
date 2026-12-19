#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// NOTE: hand-fixed (also: returns loadFileID's result, as the original's tail call does). The lifter's DAT_ macros are byte lvalues, so `DAT_00d47bbc = -1` stored 0xff and
// `-1 < DAT_00d47bbc` was always true (every file went down the sound-archive path with id 255).
// DAT_00d47bbc is an int in the original; give it its real width in this file.
#undef DAT_00d47bbc
#define DAT_00d47bbc (*(int *)&LIFT_DATA_AT(0xc47bbc))
// OpenReadMalloc @ 0x4fa4f0

/* CCD_OpenReadMalloc(void**, int) */

int CCD_OpenReadMalloc(void **param_1,int param_2)

{
  int iVar1;
  long lVar2;
  
  if (param_1 == (void **)0x0) {
    return 0;
  }
  *param_1 = (void *)0x0;
  CBios_checkAndChangeModuleFile(*(CBios **)lift_load(&PTR_pBiosU_00bc5480, 0, 8),param_2);
  if ((((uint)param_2 >> 1 < 0x9e1) &&
      (DAT_00d47bbc = CCD_fileNoToSoundCpkIdx(param_2), -1 < (*(int32_t *)&DAT_00d47bbc))) && ((*(int32_t *)&DAT_00d47bbc) != 9999)) {
    DAT_00d47bb8 = '\0';
    if ((*(int32_t *)&DAT_00d47bbc) == 0x22b8) {
      lVar2 = 0;
      do {
        if (*(int *)((long)&DAT_009f6bf0 + lVar2) == param_2) {
          *(uint32_t *)&DAT_00d47bbc = (uint32_t)(*(int *)((long)&DAT_009f6bf0 + lVar2 + 4));
          goto LAB_004fa554;
        }
        lVar2 = lVar2 + 8;
      } while (lVar2 != 0x280);
      *(uint32_t *)&DAT_00d47bbc = (uint32_t)(-1);
    }
  }
  else {
    DAT_00d47bb8 = '\x01';
    *(uint32_t *)&DAT_00d47bbc = (uint32_t)(param_2);
  }
LAB_004fa554:
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3448, 0, 8) & 1) == 0) &&
     (iVar1 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3448, 0, 8)), iVar1 != 0)) {
                    /* try { // try from 004fa604 to 004fa60f has its CatchHandler @ 004fa620 */
    fine_lib_Lib_CPKManager_Lib_CPKManager((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8));
    __cxa_guard_release(lift_load(&PTR_singleton_00bc3448, 0, 8));
  }
  iVar1 = 2;
  if (DAT_00d47bb8 == '\0') {
    iVar1 = 0;
  }
  // The original tail-calls loadFileID and returns its result (the loaded size); callers such as Title::FieldMove store it.
  return (int)fine_lib_Lib_CPKManager_loadFileID((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8),iVar1,lift_load_arg(&DAT_00d47bbc),param_1);
}


static lift_fn_register lift_reg_CCD_OpenReadMalloc(0x3fa4f0UL, (void *)static_cast<int (*)(void **, int)>(&CCD_OpenReadMalloc));
