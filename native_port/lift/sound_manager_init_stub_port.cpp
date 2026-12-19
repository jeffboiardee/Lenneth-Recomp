#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// TEMPORARY stubs for Lib_CRISoundManager::init() (ELF 0x2fedc8) and clear_reservation_sound_data() (ELF 0x300e50).
// init() creates about 60 CRI voice pools and players, which the native port cannot run. Those calls are skipped, so
// the sound manager instance keeps the zeroed state from sound_manager_get_instance_stub_port.cpp. Replace with a
// faithful port before claiming audio support.
//
// clear_reservation_sound_data() zeroes 20 reservation slots of 0x48 bytes each (0x5a0 total). The stub instance is always zeroed,
// so every reservation pointer is null and the LazyFreeManager release branch never runs. The port aborts if that
// invariant is broken, rather than silently skipping the release.
namespace {

void sound_manager_init_stub(void *) {}

lift_fn_register lift_reg_sound_manager_init_stub(0x2fedc8UL, reinterpret_cast<void *>(&sound_manager_init_stub));

void sound_manager_clear_reservation_sound_data(unsigned char *self) {
    for (unsigned long off = 0; off != 0x5a0; off += 0x48) {
        std::uint64_t reservation = 0;
        std::memcpy(&reservation, self + off + 0x180, sizeof reservation);
        if (reservation != 0) {
            std::fprintf(stderr, "Lib_CRISoundManager::clear_reservation_sound_data: non-null reservation at +0x%lx\n",
                         off + 0x180);
            std::abort();
        }
        self[off + 0x170] = 0;
        std::memset(self + off + 0x174, 0, 8);
        std::memset(self + off + 0x17c, 0, 4);
        std::memset(self + off + 0x188, 0, 8);
    }
}

lift_fn_register lift_reg_sound_manager_clear_reservation(
    0x300e50UL, reinterpret_cast<void *>(&sound_manager_clear_reservation_sound_data));

}  // namespace
