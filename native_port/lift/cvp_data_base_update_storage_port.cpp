#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

// Hand port of CVPDataBase::UpdateStorageSaveData() (ELF 0x323cac).
//
// The four save slots are read with Lib_FileManager::loadBinary (ELF 0x2f5d84). The harness's fake asset manager
// returns no data, so every read reports 0. The original then clears each slot's flag and moves on, and this port
// does the same. A non-zero read would run the XOR decode, CRC check, and StSaveData copy, which are not ported yet,
// so that branch aborts instead.
namespace {

constexpr unsigned long kLoadBinaryVaddr = 0x2f5d84UL;
constexpr int kSaveSlotCount = 4;
constexpr std::uintptr_t kHeaderArrayOffset = 0x9b8;
constexpr std::uintptr_t kBodyArrayOffset = 0x9c0;
constexpr std::uintptr_t kSlotFlagOffset = 0x9c8;
constexpr std::uintptr_t kHeaderStride = 0xdc;

using load_binary_fn = std::uint64_t (*)(void *, const char *, std::uint32_t);

std::uint64_t cvp_data_base_update_storage_save_data(void *self) {
    auto *flags = static_cast<std::uint8_t *>(self) + kSlotFlagOffset;
    auto load_binary = reinterpret_cast<load_binary_fn>(lift_resolve(kLoadBinaryVaddr));
    for (int slot = 0; slot < kSaveSlotCount; ++slot) {
        flags[slot] = 0;
        auto *header_base = *reinterpret_cast<std::uint8_t **>(static_cast<std::uint8_t *>(self) + kHeaderArrayOffset);
        std::uint64_t header_read = load_binary(header_base + slot * kHeaderStride, "", 0);
        if (header_read != 0) {
            std::fprintf(stderr,
                         "CVPDataBase::UpdateStorageSaveData: slot %d returned data, but the decode path is not ported yet\n",
                         slot);
            std::abort();
        }
    }
    return 1;
}

lift_fn_register lift_reg_cvp_data_base_update_storage_save_data(0x323cacUL,
                                                                 reinterpret_cast<void *>(
                                                                     &cvp_data_base_update_storage_save_data));

}  // namespace
