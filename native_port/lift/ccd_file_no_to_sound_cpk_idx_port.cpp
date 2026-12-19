#include <cstdint>
#include <cstring>
#include <unordered_map>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of CCD::fileNoToSoundCpkIdx(int) (vaddr 0x3fa264). The generated body inlines libc++'s
// std::map<int,int> red-black tree insert (std::__tree_balance_after_insert), which does not compile on
// the host, and indexes the ROM table as bytes. Semantics, from the decompile:
//   * first call builds a map from 0x9c7 (2503) {key, value} int pairs at 0x9f6e78 (rebased 0x8f6e78),
//     storing value + 1 (a later duplicate key overwrites an earlier one);
//   * every call does map[param_1] (inserting 0 for an unknown key) and returns the stored value - 1,
//     so an unknown key yields -1.

namespace {
constexpr std::size_t kTableEntries = 0x9c7;
constexpr std::size_t kTableVaddr = 0x8f6e78;

}  // namespace

int CCD_fileNoToSoundCpkIdx(int file_no) {
    static const std::unordered_map<int, int> table = [] {
        std::unordered_map<int, int> m;
        m.reserve(kTableEntries * 2);
        for (std::size_t i = 0; i < kTableEntries; ++i) {
            std::int32_t pair[2];
            std::memcpy(pair, &LIFT_DATA_AT(kTableVaddr + i * 8), sizeof(pair));
            m[pair[0]] = pair[1] + 1;
        }
        return m;
    }();
    const auto it = table.find(file_no);
    return it == table.end() ? -1 : it->second - 1;
}

static lift_fn_register lift_reg_ccd_file_no_to_sound_cpk_idx(
    0x3fa264UL, reinterpret_cast<void *>(static_cast<int (*)(int)>(&CCD_fileNoToSoundCpkIdx)));
