#include <sys/stat.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the save-path helpers. Both return a std::string through the sret register, which a host function
// returning the 24-byte lift_string blob by value reproduces on arm64.
//   cocos2d::FileUtilsAndroid::getWritablePath() const          ELF 0x5f5364  (Android: the app's files dir + "/")
//   fine_lib::Lib_FileManager::getSavePathStatic(std::string const&)  ELF 0x301be8  (= getWritablePath() + name)
// On the host the writable directory is VALKYRIE_SAVE_DIR, or ~/Library/Application Support/ValkyrieProfileRecomp/,
// created on first use.
//
// Host port: fine_lib::Lib_GameCenterManager::LoadGameCenterData (ELF 0x301214; generated/0x401214.c excluded because
// Ghidra drops the sret result of getSavePathStatic). It reads "vp_achive_file.bytes" from the save path and decodes
// the Google Play achievement cache. The host has no Play Games, so an existing file is reported and ignored
// (Divergence) and a missing file, the normal first-run case, behaves as in the original (nothing loaded).

std::string lift_string_to_std(const void *blob);
std::string valkyrie_save_name_remap(const std::string &name);  // lift/save_pages_port.cpp: the save page

namespace {

constexpr unsigned long kFileUtilsGetInstance = 0x5f4210UL;
constexpr unsigned long kGetDataFromFileSlot = 0x20;

lift_string to_blob(const std::string &s) {
    lift_string blob;
    std::memset(blob.lift_bytes, 0, sizeof blob.lift_bytes);
    lift_string_assign(&blob, s.data(), s.size());
    return blob;
}

void free_blob(lift_string &blob) {
    if (blob.lift_bytes[0] & 1) {
        void *heap = nullptr;
        std::memcpy(&heap, blob.lift_bytes + 16, sizeof heap);
        std::free(heap);
    }
}

const std::string &writable_dir() {
    static std::string dir;
    if (dir.empty()) {
        if (const char *env = std::getenv("VALKYRIE_SAVE_DIR"); env != nullptr && *env != '\0') {
            dir = env;
        } else if (const char *home = std::getenv("HOME"); home != nullptr && *home != '\0') {
            dir = std::string(home) + "/Library/Application Support/ValkyrieProfileRecomp";
        } else {
            dir = "./save";
        }
        if (dir.back() != '/') {
            dir += '/';
        }
        ::mkdir(dir.c_str(), 0755);
    }
    return dir;
}

lift_string file_utils_android_get_writable_path(const void *) {
    return to_blob(writable_dir());
}

lift_string lib_file_manager_get_save_path_static(const void *name) {
    return to_blob(writable_dir() + valkyrie_save_name_remap(lift_string_to_std(name)));
}

struct DataReturn {
    unsigned char bytes[24];
};

void lib_game_center_manager_load_game_center_data(void *) {
    lift_string path = to_blob(writable_dir() + "vp_achive_file.bytes");
    void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
    void *fn = lift_resolve(*reinterpret_cast<const unsigned long *>(
        *reinterpret_cast<const unsigned char *const *>(fileUtils) + kGetDataFromFileSlot));
    DataReturn data = reinterpret_cast<DataReturn (*)(const void *, const void *)>(fn)(fileUtils, &path);
    free_blob(path);
    void *bytes = nullptr;
    std::uint64_t size = 0;
    std::memcpy(&bytes, data.bytes, sizeof bytes);
    std::memcpy(&size, data.bytes + 8, sizeof size);
    if (size != 0) {
        std::fprintf(stderr, "[valkyrie] Divergence: Lib_GameCenterManager::LoadGameCenterData found %s (%llu bytes); the "
                             "Play Games achievement cache is ignored on the host\n",
                     (writable_dir() + "vp_achive_file.bytes").c_str(), static_cast<unsigned long long>(size));
    }
    std::free(bytes);
}

lift_fn_register lift_reg_file_utils_android_get_writable_path(0x5f5364UL,
                                                                reinterpret_cast<void *>(&file_utils_android_get_writable_path));
lift_fn_register lift_reg_lib_file_manager_get_save_path_static(0x301be8UL,
                                                                 reinterpret_cast<void *>(&lib_file_manager_get_save_path_static));
lift_fn_register lift_reg_lib_game_center_manager_load_game_center_data(
    0x301214UL, reinterpret_cast<void *>(&lib_game_center_manager_load_game_center_data));

}  // namespace

// For lift/lib_game_center_port.cpp (local achievements): the save folder, ending in '/'.
std::string valkyrie_writable_dir() { return writable_dir(); }

// Full host path of a save file in the writable directory (used by the type 0 loadBinary/getBinarySize ports).
std::string valkyrie_save_file_path(const char *name) {
    return writable_dir() + valkyrie_save_name_remap(name ? name : "");
}
