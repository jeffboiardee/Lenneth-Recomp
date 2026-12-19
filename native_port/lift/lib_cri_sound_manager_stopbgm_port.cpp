#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"

// Minimal stub for fine_lib::Lib_CRISoundManager::stopBGM(int) (vaddr 0x2ff3a0), called from
// TitleScene::TitleScene() (and presumably other scenes). The real implementation
// (analysis/titlescene_decomp/0x3ff3a0.c) calls criAtomExPlayer_GetStatus/_Stop and
// criAtomEx_ExecuteMain directly on CRI Audio middleware player handles. Per the established
// "defer audio" strategy (see csound_driver_hsd_initialize_port.cpp), CRI init was skipped
// entirely, so this object's player-handle fields are never populated; calling into the real
// body here would pass stale/zero handles into unstubbed CRI functions. No-op until real audio
// bring-up happens.

namespace {

void lib_cri_sound_manager_stopbgm_port(void * /*this_*/, int /*param_1*/) {}

}  // namespace

static lift_fn_register lift_reg_Lib_CRISoundManager_stopBGM(
    0x2ff3a0UL, (void *)static_cast<void (*)(void *, int)>(&lib_cri_sound_manager_stopbgm_port));
