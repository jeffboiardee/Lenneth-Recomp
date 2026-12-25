#include "native_port/lift/fn_table.h"
#include "native_port/src/game_data.h"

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
// for save data: type 0 reads <writable dir>/<name> (save_path_port.cpp, the same directory getSavePathStatic and the
// Debugs::saveBinary port write to); type 2 opens an absolute path as given and otherwise falls back to the asset root.
// A missing file returns 0, like the original.
//
// Divergence: _loadBinary/_getBinarySize construct the Debugs singleton behind a guard (GOT 0xac2578) before the
// call. Debugs::loadBinary/getBinarySize do not use `this`, so the ports skip the singleton.
//
// CVPSystemData::Load itself is translated from the disassembly (generated/0x424e28.c).
std::string valkyrie_save_file_path(const char *name);
void valkyrie_skill_memory_save_read(const char *name);  // lift/skill_memory_port.cpp

namespace {

constexpr std::uint32_t kTypeAsset = 1;
constexpr std::uint32_t kTypeSave = 0;
constexpr std::uint32_t kTypeFullPath = 2;

// Save names are plain file names inside the writable directory.
std::FILE *open_save(const char *name) {
    if (name == nullptr || name[0] == '\0' || std::strchr(name, '/') != nullptr || std::strstr(name, "..") != nullptr) {
        return nullptr;
    }
    std::FILE *f = std::fopen(valkyrie_save_file_path(name).c_str(), "rb");
    if (f != nullptr) valkyrie_skill_memory_save_read(name);
    return f;
}

std::FILE *open_by_type(const char *name, std::uint32_t type);

// Opens an asset by its bundle-relative name, rejecting absolute paths and parent references like the asset shim.
std::FILE *open_asset(const char *name) {
    if (name == nullptr || name[0] == '\0' || name[0] == '/' || std::strstr(name, "..") != nullptr) {
        return nullptr;
    }
    const std::string path = valkyrie_asset_root() + "/" + name;
    return std::fopen(path.c_str(), "rb");
}

std::FILE *open_by_type(const char *name, std::uint32_t type) {
    switch (type) {
        case kTypeSave:
            return open_save(name);
        case kTypeAsset:
            return open_asset(name);
        case kTypeFullPath:
            if (name != nullptr && name[0] == '/') {
                return std::fopen(name, "rb");
            }
            return open_asset(name);
        default:
            return nullptr;
    }
}

long file_size(const char *name, std::uint32_t type) {
    std::FILE *f = open_by_type(name, type);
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
    std::FILE *f = open_by_type(name, type);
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
    if (static_cast<std::uint32_t>(type) > kTypeFullPath) {
        return 0;
    }
    const long size = file_size(name, static_cast<std::uint32_t>(type));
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


}  // namespace
