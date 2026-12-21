#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// fullPathForFilename (FileUtils slot 0x40) with host strings: its table entry takes the game's layout
// (file_utils_path_port.cpp), so host code calls the host port by name.
std::string valkyrie_file_utils_full_path(const void *self, const std::string &filename);

// Hand ports of the ss::ResourceManager data loaders (SS5Player for cocos2d-x), from the lifted bodies
// analysis/ss_decomp/0x4043fc.c, 0x403d60.c, 0x403ad8.c. Each returns the data key std::string through sret, and
// Ghidra drops that plus one register argument (in_x3/in_x8), so they are written out here.
//   addData(std::string const &ssbpPath, std::string const &imageBaseDir)                       ELF 0x3043fc
//   addDataWithKey(std::string const &key, std::string const &ssbpPath, std::string const &dir) ELF 0x303d60
//   addData(std::string const &key, ProjectData const *data, std::string const &imageBaseDir)   ELF 0x303ad8
// ResourceManager: vtable, then the std::map<std::string, ResourceSet*> at +0x10 (ndk_map.h layout).
// ResourceSet (0x30): vtable (GOT 0xac2ab8 + 0x10), +0x8 ProjectData*, +0x10 isDataAutoRelease, +0x18 EffectCache*,
// +0x20 CellCache*, +0x28 AnimeCache*. ProjectData: +0xc offset of its imageBaseDir string (0 = none).

std::string lift_string_to_std(const void *blob);

namespace {

constexpr unsigned long kResourceSetVtableSlot = 0xac2ab8;
constexpr unsigned long kFileUtilsGetInstance = 0x5f4210UL;
constexpr unsigned long kFullPathSlot = 0x40;
constexpr unsigned long kGetFileDataSlot = 0x30;
constexpr unsigned long kCellCacheInit = 0x30aeb4UL;
constexpr unsigned long kEffectCacheInit = 0x30b65cUL;
constexpr unsigned long kAnimeCacheInit = 0x30d48cUL;

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

void *vslot_fn(void *obj, unsigned long off) {
    return lift_resolve(*reinterpret_cast<unsigned long *>(*reinterpret_cast<unsigned char **>(obj) + off));
}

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
        ::operator delete(heap);
    }
}

lift_tree *data_map(void *self) {
    return reinterpret_cast<lift_tree *>(static_cast<unsigned char *>(self) + 0x10);
}

// addData(key, data, imageBaseDir): builds the caches and the ResourceSet and maps key to it.
lift_string resource_manager_add_data(void *self, const void *keyBlob, const void *data, const void *imageBaseDirBlob) {
    std::string baseDir = lift_string_to_std(imageBaseDirBlob);
    if (baseDir.empty()) {
        if (int off = get<int>(data, 0xc)) {
            baseDir = reinterpret_cast<const char *>(static_cast<const unsigned char *>(data) + off);
        }
    }
    lift_string baseDirBlob = to_blob(baseDir);

    void *cellCache = ::operator new(0x48);
    std::memset(cellCache, 0, 0x48);
    lift_fcall(kCellCacheInit, cellCache, data, &baseDirBlob);

    void *effectCache = ::operator new(0x18);
    std::memset(effectCache, 0, 0x18);
    put<void *>(effectCache, 0, static_cast<unsigned char *>(effectCache) + 8);  // empty map: begin = end node
    lift_fcall(kEffectCacheInit, effectCache, data, &baseDirBlob, cellCache);

    void *animeCache = ::operator new(0x18);
    std::memset(animeCache, 0, 0x18);
    put<void *>(animeCache, 0, static_cast<unsigned char *>(animeCache) + 8);
    lift_fcall(kAnimeCacheInit, animeCache, data);

    auto *rs = static_cast<unsigned char *>(::operator new(0x30));
    std::memset(rs, 0, 0x30);
    put<void *>(rs, 0x0, reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(kResourceSetVtableSlot), 0, 8)) + 0x10);
    put(rs, 0x8, data);
    put<std::uint8_t>(rs, 0x10, 0);
    put(rs, 0x18, effectCache);
    put(rs, 0x20, cellCache);
    put(rs, 0x28, animeCache);

    // std::pair<const std::string, ResourceSet*>: key blob followed by the value.
    alignas(8) unsigned char pair[0x20];
    std::memcpy(pair, keyBlob, 24);
    std::memcpy(pair + 0x18, &rs, sizeof rs);
    lift_tree_emplace_unique_key_args(data_map(self), keyBlob, pair);
    free_blob(baseDirBlob);

    lift_string result;
    std::memcpy(&result, keyBlob, sizeof result);
    return to_blob(lift_string_to_std(&result));
}

// addDataWithKey(key, ssbpPath, imageBaseDir): reads the .ssbp through FileUtils, defaults the image directory to the
// file's directory, then addData; the set owns the bytes (isDataAutoRelease).
lift_string resource_manager_add_data_with_key(void *self, const void *keyBlob, const void *ssbpPathBlob,
                                               const void *imageBaseDirBlob) {
    void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
    const std::string ssbpPath = lift_string_to_std(ssbpPathBlob);
    using FullPathFn = std::string (*)(const void *, const std::string &);
    const std::string fullPath = valkyrie_file_utils_full_path(fileUtils, ssbpPath);
    using GetFileDataFn = void *(*)(const void *, const std::string &, const char *, long *);
    long size = 0;
    void *data = reinterpret_cast<GetFileDataFn>(vslot_fn(fileUtils, kGetFileDataSlot))(fileUtils, fullPath, "rb", &size);
    if (data == nullptr) {
        std::fprintf(stderr, "ss::ResourceManager: Can't load project data > %s\n", ssbpPath.c_str());
        lift_string empty = to_blob(std::string());
        return empty;
    }
    std::string baseDir = lift_string_to_std(imageBaseDirBlob);
    if (baseDir.empty() && get<int>(data, 0xc) == 0) {
        if (std::size_t slash = ssbpPath.rfind('/'); slash != std::string::npos) {
            baseDir = ssbpPath.substr(0, slash + 1);
        }
    }
    lift_string baseDirBlob = to_blob(baseDir);
    lift_string key = resource_manager_add_data(self, keyBlob, data, &baseDirBlob);
    free_blob(baseDirBlob);
    lift_tree_node *node = lift_tree_find_node(data_map(self), keyBlob);
    if (node != lift_tree_end(data_map(self))) {
        put<std::uint8_t>(node->value, 0x10, 1);
    }
    return key;
}

// addData(ssbpPath, imageBaseDir): the key is the file name without directory and extension.
lift_string resource_manager_add_data_file(void *self, const void *ssbpPathBlob, const void *imageBaseDirBlob) {
    std::string key = lift_string_to_std(ssbpPathBlob);
    if (std::size_t slash = key.rfind('/'); slash != std::string::npos) {
        key = key.substr(slash + 1);
    }
    if (std::size_t dot = key.rfind('.'); dot != std::string::npos) {
        key = key.substr(0, dot);
    }
    lift_string keyBlob = to_blob(key);
    lift_string result = resource_manager_add_data_with_key(self, &keyBlob, ssbpPathBlob, imageBaseDirBlob);
    free_blob(keyBlob);
    return result;
}

lift_fn_register lift_reg_rm_add_data(0x303ad8UL, reinterpret_cast<void *>(&resource_manager_add_data));
lift_fn_register lift_reg_rm_add_data_with_key(0x303d60UL, reinterpret_cast<void *>(&resource_manager_add_data_with_key));
lift_fn_register lift_reg_rm_add_data_file(0x3043fcUL, reinterpret_cast<void *>(&resource_manager_add_data_file));

}  // namespace
