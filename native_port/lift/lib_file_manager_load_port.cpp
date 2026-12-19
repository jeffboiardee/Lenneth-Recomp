#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

// Hand ports of fine_lib::Lib_FileManager::loadBinary(void*, char const*, LoadBinaryType) (ELF 0x2f5d84),
// CVPSystemData::Load() (ELF 0x324e28), and the debug file helpers built on loadBinary: _loadBinary (ELF 0x3a5860),
// _getBinarySize (ELF 0x3a5910), Debugs::loadBinary (ELF 0x3a7f94) and Debugs::getBinarySize (ELF 0x3a7fb4).
//
// loadBinary types: 0 reads a save file from the writable path (fileNameLoadStatic), 1 reads a bundled asset by name
// (rFileNameLoadStatic -> FileUtils::getDataFromFile), 2 resolves the name with FileUtils::fullPathForFilename first.
// Type 1 reads the file from VALKYRIE_ASSET_ROOT, where the asset shim (asset_manager_shim.cpp) also reads, and
// copies all of it into the destination like the original's memcpy of the cocos2d::Data. Types 0 and 2 are only used
// for save data, which is not ported yet (step 13): they return 0, the original's result for a missing file.
//
// Divergence: _loadBinary/_getBinarySize construct the Debugs singleton behind a guard (GOT 0xac2578) before the
// call. Debugs::loadBinary/getBinarySize do not use `this`, so the ports skip the singleton.
//
// CVPSystemData::Load copies the decoded save into the StSaveData singleton. That branch needs a type 0 read to
// return data, which it cannot yet, so a non-empty read aborts instead of running unverified code.
namespace {

constexpr std::uint32_t kTypeAsset = 1;

// Opens an asset by its bundle-relative name, rejecting absolute paths and parent references like the asset shim.
std::FILE *open_asset(const char *name) {
    if (name == nullptr || name[0] == '\0' || name[0] == '/' || std::strstr(name, "..") != nullptr) {
        return nullptr;
    }
    const std::string path = std::string(VALKYRIE_ASSET_ROOT) + "/" + name;
    return std::fopen(path.c_str(), "rb");
}

long asset_size(const char *name) {
    std::FILE *f = open_asset(name);
    if (f == nullptr) {
        return 0;
    }
    long size = 0;
    if (std::fseek(f, 0, SEEK_END) == 0) {
        size = std::ftell(f);
    }
    std::fclose(f);
    return size < 0 ? 0 : size;
}

std::uint64_t lib_file_manager_load_binary(void *dest, const char *name, std::uint32_t type) {
    if (type != kTypeAsset) {
        return 0;
    }
    std::FILE *f = open_asset(name);
    if (f == nullptr) {
        return 0;
    }
    std::size_t total = 0;
    if (dest != nullptr) {
        unsigned char *out = static_cast<unsigned char *>(dest);
        std::size_t n = 0;
        while ((n = std::fread(out + total, 1, 65536, f)) > 0) {
            total += n;
        }
    }
    std::fclose(f);
    return total;
}

// FileUtils::getFileSize returns -1 for a missing file; the callers treat any size <= 0 as "not found".
long get_binary_size(const char *name, int type) {
    if (static_cast<std::uint32_t>(type) != kTypeAsset) {
        return type == 0 || type == 2 ? -1 : 0;
    }
    const long size = asset_size(name);
    return size > 0 ? size : -1;
}

std::uint64_t debug_load_binary(unsigned char *dest, const char *name, int type) {
    return lib_file_manager_load_binary(dest, name, static_cast<std::uint32_t>(type));
}
long debug_get_binary_size(const char *name, int type) { return get_binary_size(name, type); }
std::uint64_t debugs_load_binary(void *, unsigned char *dest, const char *name, int type) {
    return debug_load_binary(dest, name, type);
}
long debugs_get_binary_size(void *, const char *name, int type) { return get_binary_size(name, type); }

lift_fn_register lift_reg_debug_load_binary(0x3a5860UL, reinterpret_cast<void *>(&debug_load_binary));
lift_fn_register lift_reg_debug_get_binary_size(0x3a5910UL, reinterpret_cast<void *>(&debug_get_binary_size));
lift_fn_register lift_reg_debugs_load_binary(0x3a7f94UL, reinterpret_cast<void *>(&debugs_load_binary));
lift_fn_register lift_reg_debugs_get_binary_size(0x3a7fb4UL, reinterpret_cast<void *>(&debugs_get_binary_size));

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
