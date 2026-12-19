#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x3f35f4

/* fine_lib_Lib_ConnectProt_getInstance() */

undefined4 * fine_lib_Lib_ConnectProt_getInstance(void)

{
  int iVar1;
  
  if (((DAT_00c234e0 & 1) == 0) && (iVar1 = __cxa_guard_acquire(&DAT_00c234e0), iVar1 != 0)) {
    *(uint32_t *)&DAT_00c1e480 = (uint32_t)(0);
    *(uint64_t *)&DAT_00c234c8 = (uint64_t)(0);
    *(uint64_t *)&DAT_00c234d8 = (uint64_t)(0);
    *(uint64_t *)&DAT_00c234d0 = (uint64_t)(0);
    memset(&DAT_00c1e488,0,0x503c);
    lift_cxa_atexit(lift_load(&PTR__Lib_ConnectProt_00bc3120, 0, 8),&DAT_00c1e480,&PTR_LOOP_00b784e0);
    __cxa_guard_release(&DAT_00c234e0);
  }
  return (undefined4 *)&DAT_00c1e480;
}


static lift_fn_register lift_reg_fine_lib_Lib_ConnectProt_getInstance(0x2f35f4UL, (void *)static_cast<undefined4 * (*)()>(&fine_lib_Lib_ConnectProt_getInstance));
