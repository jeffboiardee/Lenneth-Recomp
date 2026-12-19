#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"

// Minimal stub for CSoundDriver::HsdInitialize(unsigned int) (vaddr 0x4c6e6c), called once from
// remain() during boot. The real implementation (analysis/xplibgpu_decomp/0x5c6e6c.c) calls
// pspSasInit() (PSP low-level sound hardware init) and fine_lib::Lib_CRISoundManager::getInstance()/
// init() (the CRI Audio middleware wrapper around the .cpk archives). Per the agreed "defer audio like
// we deferred GPU drawing" strategy, those two calls are skipped for now so boot can reach CBios/module
// loading without pulling in the whole CRI subsystem; only the one piece of state the rest of the code
// may read back (DAT_00d50890, set to the uint argument) is preserved. Real sound bring-up (CRI/PSP SAS)
// is a separate follow-up.

#define DAT_00d50890 LIFT_DATA_AT(0xc50890)

namespace {

void csound_driver_hsd_initialize_port(unsigned int param_1) {
  *(unsigned long long *)&DAT_00d50890 = param_1;
}

}  // namespace

static lift_fn_register lift_reg_CSoundDriver_HsdInitialize(
    0x4c6e6cUL, (void *)static_cast<void (*)(unsigned int)>(&csound_driver_hsd_initialize_port));
