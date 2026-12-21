#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Debugs::saveBinary(unsigned char*, int, char const*, int) (vaddr 0x3a78c0). The generated
// body calls two sret-returning helpers (Lib_FileManager::getSavePathStatic, Lib_FileManager::
// getOSConvertPath, and FileUtils::fullPathForFilename) as plain pointer-argument functions, which drops
// the hidden sret register and corrupts memory (the decompiler mis-attributes the real string-return
// argument as an "extraout" register read). `self` (the Debugs instance) is never read by the original
// body, so this port only needs the four parameters.
//
// path_kind selects how the path is resolved:
//   0 -> Lib_FileManager::getSavePathStatic(name)        (the game's save directory + name)
//   1 -> Lib_FileManager::getOSConvertPath(name)          (identity on this host, see cssbp_create_ssae_port.cpp)
//   2 -> FileUtils::fullPathForFilename(name)             (asset-search path resolution)
// then the bytes are written through FileUtils::writeDataToFile.

std::string lift_string_to_std(const void *blob);
// lift/file_utils_path_port.cpp: FileUtils::writeDataToFile with a host std::string path.
bool valkyrie_file_utils_write_data_to_file(const void *self, const void *data, const std::string &path);

namespace {

constexpr unsigned long kFileUtilsGetInstance = 0x5f4210UL;
constexpr unsigned long kGetSavePathStaticVaddr = 0x301be8UL;
constexpr unsigned long kFullPathForFilenameVaddr = 0x726560UL;

struct DataView {
    const unsigned char *bytes;
    long size;
};

void debugs_save_binary_impl(const unsigned char *data, int data_len, const char *name, int path_kind) {
    std::string path;
    switch (path_kind) {
        case 2: {
            void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
            using FullPathFn = std::string (*)(const void *, const std::string &);
            path = reinterpret_cast<FullPathFn>(lift_resolve(kFullPathForFilenameVaddr))(fileUtils, name);
            break;
        }
        case 1:
            // Lib_FileManager::getOSConvertPath is an identity pass-through on this host.
            path = name;
            break;
        case 0:
        default: {
            if (path_kind != 0) {
                return;
            }
            lift_string name_blob{};
            lift_string_lift_string(&name_blob, name);
            using GetSavePathFn = lift_string (*)(const void *);
            lift_string result_blob = reinterpret_cast<GetSavePathFn>(lift_resolve(kGetSavePathStaticVaddr))(&name_blob);
            if (name_blob.lift_bytes[0] & 1) {
                void *heap = nullptr;
                std::memcpy(&heap, name_blob.lift_bytes + 16, sizeof heap);
                std::free(heap);
            }
            path = lift_string_to_std(&result_blob);
            if (result_blob.lift_bytes[0] & 1) {
                void *heap = nullptr;
                std::memcpy(&heap, result_blob.lift_bytes + 16, sizeof heap);
                std::free(heap);
            }
            break;
        }
    }

    void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
    DataView view{data, data_len};
    valkyrie_file_utils_write_data_to_file(fileUtils, &view, path);
}

}  // namespace

// Callers in other generated files (e.g. _saveBinary, 0x4a5650.c) invoke this directly by its decompiled
// C++ symbol name (declared in engine_stubs.h), not through the vaddr-indexed function table, so it must
// keep external linkage under the exact name/signature.
void Debugs_saveBinary(Debugs *, uchar *param_1, int param_2, char *param_3, int param_4) {
    debugs_save_binary_impl(param_1, param_2, param_3, param_4);
}

static lift_fn_register lift_reg_debugs_save_binary(0x3a78c0UL, reinterpret_cast<void *>(&Debugs_saveBinary));
