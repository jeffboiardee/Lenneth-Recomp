#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

// Hand ports of fine_lib::Lib_FileManager::loadBinary(void*, char const*, LoadBinaryType) (ELF 0x2f5d84) and
// CVPSystemData::Load() (ELF 0x324e28).
//
// loadBinary reads through cocos2d::FileUtils, which the harness backs with a fake Android asset manager
// (src/main.cpp setAssetManager). The fake returns no data, so the port returns 0 and leaves the destination untouched,
// matching the original's result for a missing file. Replace with real file backing before claiming save support.
//
// CVPSystemData::Load copies the decoded save into the StSaveData singleton. That branch needs loadBinary to return
// data, which it cannot yet, so a non-empty read aborts instead of running unverified code.
namespace {

std::uint64_t lib_file_manager_load_binary(void *, const char *, std::uint32_t) {
    return 0;
}

lift_fn_register lift_reg_lib_file_manager_load_binary(0x2f5d84UL,
                                                       reinterpret_cast<void *>(&lib_file_manager_load_binary));

std::uint64_t cvp_system_data_load() {
    void *buffer = std::malloc(0x594);
    if (buffer == nullptr) {
        return 0;
    }
    std::uint64_t size = lib_file_manager_load_binary(buffer, "VP_SYSTEMDATA", 0);
    if (static_cast<std::int32_t>(size) == 0) {
        std::free(buffer);
        return 0;
    }
    std::fprintf(stderr, "CVPSystemData::Load: VP_SYSTEMDATA returned data, but the decode path is not ported yet\n");
    std::abort();
}

lift_fn_register lift_reg_cvp_system_data_load(0x324e28UL, reinterpret_cast<void *>(&cvp_system_data_load));

}  // namespace
