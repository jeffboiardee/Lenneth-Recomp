#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// remain @ 0x4d8624

/* remain(int) */

extern "C" long FResetGraph(...);
extern "C" void InitRandom(uint param_1);

extern "C" void remain(int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  long *plVar4;
  
  plVar4 = (long *)(lift_new(0x3b8));
  *plVar4 = (long)((*(unsigned char **)&PTR_vtable_00bc21a0) + 0x10);
                    /* try { // try from 004d8658 to 004d865b has its CatchHandler @ 004d8700 */
  CCD_CCD((CCD *)(plVar4 + 2));
                    /* try { // try from 004d8660 to 004d8663 has its CatchHandler @ 004d86fc */
  CDebug_CDebug((CDebug *)(plVar4 + 3));
                    /* try { // try from 004d8668 to 004d866f has its CatchHandler @ 004d86f8 */
  CCommonMemory_CCommonMemory((CCommonMemory *)(plVar4 + 5));
                    /* try { // try from 004d8674 to 004d867b has its CatchHandler @ 004d86e8 */
  CSoundDriver_CSoundDriver((CSoundDriver *)(plVar4 + 0x14));
  puVar3 = (decltype(puVar3))lift_load(&PTR_pSound_00bc5c48, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_pBios_00bbfe88, 0, 8);
  *(long **)lift_load(&PTR_pBios_00bbfe88, 0, 8) = plVar4;
  *(long **)puVar2 = plVar4;
  *(CSoundDriver **)puVar3 = (CSoundDriver *)(plVar4 + 0x14);
  xpLibgpu_ResetGraph(0);
  FResetGraph();
  xpLibpad_Init();
  if (param_1 == 0) {
    InitRandom(0x4e421714);
  }
  // Hand-fixed: HsdInitialize is a member (this = the CSoundDriver at pBios+0xa0, arg 0xffffffff per the
  // disassembly at 0x3d86c0); Ghidra passed the pointer truncated to uint as the only argument.
  CSoundDriver_HsdInitialize(*(CSoundDriver **)puVar3, 0xffffffffu);
  CBios_checkAndChangeModuleFile(*(CBios **)puVar1,1);
  return;
}


static lift_fn_register lift_reg_remain(0x3d8624UL, (void *)static_cast<void (*)(int)>(&remain));
