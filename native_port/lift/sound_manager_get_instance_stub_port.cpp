#include <cstdint>

#include "native_port/lift/fn_table.h"

// TEMPORARY stub for Lib_CRISoundManager::getInstance() (ELF 0x2e09e4). It returns a zero-filled instance, which
// matches the original constructor's field initialisation, but no audio is set up. Replace with a faithful port before
// claiming sound support.
namespace {

alignas(16) std::uint8_t g_sound_manager_stub_instance[0x7a8];

void *sound_manager_get_instance_stub() {
    return g_sound_manager_stub_instance;
}

lift_fn_register lift_reg_sound_manager_get_instance_stub(0x2e09e4UL,
                                                          reinterpret_cast<void *>(&sound_manager_get_instance_stub));

// TEMPORARY no-op for Lib_CRISoundManager::update() (ELF 0x2ff614), paired with the instance stub above.
void sound_manager_update_stub(void *) {}

lift_fn_register lift_reg_sound_manager_update_stub(0x2ff614UL, reinterpret_cast<void *>(&sound_manager_update_stub));

}  // namespace
