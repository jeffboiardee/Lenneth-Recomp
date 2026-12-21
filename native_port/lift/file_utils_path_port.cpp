#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/data_image.h"

#include <sys/types.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>

// Hand ports of the cocos2d FileUtils path helpers and asset reads. Virtual slots are read from
// the object's vptr, so Android overrides are reached through the vtable as in the binary.

struct AAssetManager;
struct AAsset;
extern "C" AAsset *AAssetManager_open(AAssetManager *mgr, const char *filename, int mode);
extern "C" off_t AAsset_getLength(AAsset *asset);
extern "C" int AAsset_read(AAsset *asset, void *buf, std::size_t count);
extern "C" void AAsset_close(AAsset *asset);

std::string lift_string_to_std(const void *blob);

namespace {
const unsigned char *as_bytes(const void *self) { return static_cast<const unsigned char *>(self); }

const std::string &root_of(const void *self) {
    return *reinterpret_cast<const std::string *>(as_bytes(self) + 0x60);
}

void *vtable_slot(const void *self, unsigned long offset) {
    const unsigned char *vptr = *reinterpret_cast<const unsigned char *const *>(self);
    return lift_resolve(*reinterpret_cast<const unsigned long *>(vptr + offset));
}

[[noreturn]] void unsupported(const char *what) {
    std::fprintf(stderr, "[valkyrie] unsupported FileUtils path case: %s\n", what);
    std::abort();
}

// PTR_obbfile holds the address of FileUtilsAndroid::obbfile, so the archive pointer is the value stored there.
bool obb_archive_loaded() {
    auto *obbfile_addr = *reinterpret_cast<void *const *>(&PTR_obbfile_00bc53a8);
    return obbfile_addr != nullptr && *static_cast<void *const *>(obbfile_addr) != nullptr;
}

using GetNewFilenameFn = std::string (*)(const void *, const std::string &);
using IsFileExistFn = bool (*)(const void *, const std::string &);
using FullPathForDirFn = std::string (*)(const void *, const std::string &, const std::string &);
using GetPathForFilenameFn = std::string (*)(const void *, const std::string &, const std::string &,
                                             const std::string &);
using IsAbsolutePathFn = bool (*)(const void *, const std::string &);
using IsPopupNotifyFn = bool (*)(const void *);

bool file_utils_android_is_absolute_path(const void *self, const std::string &path) {
    if (!path.empty() && path[0] == '/') {
        return true;
    }
    const std::string &root = root_of(self);
    if (root.empty()) {
        return true;
    }
    return path.compare(0, root.size(), root) == 0;
}

// The filename map at this+0x8 is only populated by setFilenameLookupDictionary. A populated
// map needs its lookup ported, so that case stops here instead of returning the wrong name.
std::string file_utils_get_new_filename(const void *self, const std::string &filename) {
    const std::size_t map_size = *reinterpret_cast<const std::size_t *>(as_bytes(self) + 0x18);
    if (map_size != 0) {
        unsupported("FileUtils::getNewFilename with a populated lookup map");
    }
    return filename;
}

std::string file_utils_android_get_new_filename(const void *self, const std::string &filename) {
    GetNewFilenameFn base = reinterpret_cast<GetNewFilenameFn>(lift_resolve(0x726094UL));
    std::string result = base(self, filename);
    if (result.find("../") != std::string::npos) {
        unsupported("FileUtilsAndroid::getNewFilename rewrite of \"../\"");
    }
    return result;
}

bool file_utils_android_is_file_exist(const void *self, const std::string &path) {
    if (path.empty()) {
        return false;
    }
    if (path[0] == '/') {
        std::FILE *stream = std::fopen(path.c_str(), "r");
        if (stream == nullptr) {
            return false;
        }
        std::fclose(stream);
        return true;
    }

    std::string relative = path;
    const std::string &root = root_of(self);
    if (!root.empty() && path.compare(0, root.size(), root) == 0) {
        relative = path.substr(root.size());
    }

    if (obb_archive_loaded()) {
        unsupported("FileUtilsAndroid::isFileExistInternal with an OBB archive");
    }

    void *manager = *reinterpret_cast<void *const *>(&PTR_assetmanager_00bc22f8);
    if (manager == nullptr) {
        return false;
    }
    AAsset *asset = AAssetManager_open(static_cast<AAssetManager *>(manager), relative.c_str(), 0);
    if (asset == nullptr) {
        return false;
    }
    AAsset_close(asset);
    return true;
}

std::string file_utils_get_full_path_for_directory_and_filename(const void *self,
                                                                const std::string &directory,
                                                                const std::string &filename) {
    std::string path = directory;
    if (!directory.empty() && directory.back() != '/') {
        path += '/';
    }
    path += filename;
    if (!reinterpret_cast<IsFileExistFn>(vtable_slot(self, 0x150))(self, path)) {
        path.clear();
    }
    return path;
}

std::string file_utils_get_path_for_filename(const void *self, const std::string &filename,
                                             const std::string &resolution_directory,
                                             const std::string &search_path) {
    std::string directory;
    std::string file = filename;
    const std::size_t slash = filename.rfind('/');
    if (slash != std::string::npos) {
        directory = filename.substr(0, slash + 1);
        file = filename.substr(slash + 1);
    }
    std::string combined = search_path + directory + resolution_directory;
    return reinterpret_cast<FullPathForDirFn>(vtable_slot(self, 0x168))(self, combined, file);
}

// The binary keeps this cache in the map at this+0x78. The hand port keeps it host-side, keyed by
// the object, because libc++ hash-table internals cannot be called from the host build. Nothing
// else writes the binary's map, so only purgeCachedEntries would diverge if it were ever called.
std::map<const void *, std::unordered_map<std::string, std::string>> &fullpath_cache() {
    static std::map<const void *, std::unordered_map<std::string, std::string>> cache;
    return cache;
}

std::string file_utils_full_path_for_filename(const void *self, const std::string &filename) {
    if (filename.empty()) {
        return std::string();
    }
    if (reinterpret_cast<IsAbsolutePathFn>(vtable_slot(self, 0x100))(self, filename)) {
        return filename;
    }

    auto &cache = fullpath_cache()[self];
    auto cached = cache.find(filename);
    if (cached != cache.end()) {
        return cached->second;
    }

    const std::string new_filename =
        reinterpret_cast<GetNewFilenameFn>(vtable_slot(self, 0x148))(self, filename);

    // Outer loop walks the vector at +0x48, inner walks +0x30. The virtual call takes the +0x30
    // element as resolutionDirectory and the +0x48 element as searchPath.
    const unsigned char *bytes = as_bytes(self);
    const std::string *search_begin = *reinterpret_cast<const std::string *const *>(bytes + 0x48);
    const std::string *search_end = *reinterpret_cast<const std::string *const *>(bytes + 0x50);
    const std::string *resolution_begin = *reinterpret_cast<const std::string *const *>(bytes + 0x30);
    const std::string *resolution_end = *reinterpret_cast<const std::string *const *>(bytes + 0x38);
    for (const std::string *search = search_begin; search != search_end; ++search) {
        for (const std::string *resolution = resolution_begin; resolution != resolution_end;
             ++resolution) {
            std::string path = reinterpret_cast<GetPathForFilenameFn>(vtable_slot(self, 0x160))(
                self, new_filename, *resolution, *search);
            if (!path.empty()) {
                cache[filename] = path;
                return path;
            }
        }
    }

    // Virtual slot +0xa0 is isPopupNotify(); the original then CCLOGs the miss.
    if (reinterpret_cast<IsPopupNotifyFn>(vtable_slot(self, 0xa0))(self)) {
        std::fprintf(stderr, "cocos2d: fullPathForFilename: No file found at %s. Possible missing file.\n",
                     filename.c_str());
    }
    return std::string();
}

// FileUtils::setPopupNotify(bool) (0x728e5c) and isPopupNotify() (0x728e6c): the flag is the static byte at 0xb14b10.
void file_utils_set_popup_notify(const void *, bool notify) { LIFT_DATA_AT(0xb14b10) = notify ? 1 : 0; }
bool file_utils_is_popup_notify(const void *) { return LIFT_DATA_AT(0xb14b10) != 0; }

// The buffer passed to getContents has a vptr into this host table. getContents reads the resize
// and data slots through the same +0x10 and +0x18 offsets the binary uses.
struct HostData {
    unsigned char *bytes;
    long size;
};

struct ContentsBuffer {
    const void *const *vptr;
    HostData *data;
};

void buffer_resize(void *self, long len) {
    HostData *data = static_cast<ContentsBuffer *>(self)->data;
    if (len == 0) {
        std::free(data->bytes);
        data->bytes = nullptr;
    } else {
        void *bytes = std::realloc(data->bytes, static_cast<std::size_t>(len));
        if (bytes == nullptr) {
            unsupported("FileUtils buffer resize failed");
        }
        data->bytes = static_cast<unsigned char *>(bytes);
    }
    data->size = len;
}

void *buffer_data(void *self) { return static_cast<ContentsBuffer *>(self)->data->bytes; }

const void *const *contents_buffer_vtable() {
    static const void *const table[4] = {
        nullptr, nullptr, reinterpret_cast<void *>(&buffer_resize),
        reinterpret_cast<void *>(&buffer_data)};
    return table;
}

using FullPathFn = std::string (*)(const void *, const std::string &);
using GetContentsFn = int (*)(const void *, const std::string &, void *);
using ResizeFn = void (*)(void *, long);
using DataFn = void *(*)(void *);

void *buffer_slot(void *buf, unsigned long offset) {
    const unsigned char *vptr = *reinterpret_cast<const unsigned char *const *>(buf);
    return lift_resolve(*reinterpret_cast<const unsigned long *>(vptr + offset));
}

int file_utils_android_get_contents(const void *self, const std::string &filename, void *buf) {
    if (filename.empty()) {
        return 1;
    }
    // fullPathForFilename (slot 0x40; FileUtilsAndroid does not override it) by name: its table entry takes and
    // returns the game's string layout (file_utils_full_path_for_filename_game).
    const std::string full_path = file_utils_full_path_for_filename(self, filename);
    if (!full_path.empty() && full_path[0] == '/') {
        // Absolute paths (the save directory) are read with stdio, as FileUtilsAndroid does for non-asset files.
        std::FILE *stream = std::fopen(full_path.c_str(), "rb");
        if (stream == nullptr) {
            return 2;
        }
        std::fseek(stream, 0, SEEK_END);
        const long len = std::ftell(stream);
        std::fseek(stream, 0, SEEK_SET);
        reinterpret_cast<ResizeFn>(buffer_slot(buf, 0x10))(buf, len);
        void *data = reinterpret_cast<DataFn>(buffer_slot(buf, 0x18))(buf);
        const std::size_t read = len > 0 ? std::fread(data, 1, static_cast<std::size_t>(len), stream) : 0;
        std::fclose(stream);
        if (static_cast<long>(read) < len) {
            reinterpret_cast<ResizeFn>(buffer_slot(buf, 0x10))(buf, static_cast<long>(read));
            return 3;
        }
        return 0;
    }

    std::string relative = full_path;
    static const char kAssetRoot[] = "assets/";
    const std::size_t root_len = sizeof(kAssetRoot) - 1;
    if (relative.compare(0, root_len, kAssetRoot) == 0) {
        relative = relative.substr(root_len);
    }

    if (obb_archive_loaded()) {
        unsupported("FileUtilsAndroid::getContents with an OBB archive");
    }

    void *manager = *reinterpret_cast<void *const *>(&PTR_assetmanager_00bc22f8);
    if (manager == nullptr) {
        std::fprintf(stderr, "[valkyrie] FileUtilsAndroid::assetmanager is null\n");
        return 4;
    }
    AAsset *asset = AAssetManager_open(static_cast<AAssetManager *>(manager), relative.c_str(), 0);
    if (asset == nullptr) {
        std::fprintf(stderr, "[valkyrie] asset is nullptr: %s\n", relative.c_str());
        return 2;
    }

    const long long len = AAsset_getLength(asset);
    reinterpret_cast<ResizeFn>(buffer_slot(buf, 0x10))(buf, static_cast<long>(len));
    void *data = reinterpret_cast<DataFn>(buffer_slot(buf, 0x18))(buf);
    const int read = len > 0 ? AAsset_read(asset, data, static_cast<std::size_t>(len)) : 0;
    AAsset_close(asset);

    if (len > read) {
        if (read >= 0) {
            reinterpret_cast<ResizeFn>(buffer_slot(buf, 0x10))(buf, read);
        }
        return 3;
    }
    return 0;
}

// FileUtils::getFileData: returns the file bytes through getContents and hands ownership to the
// caller. The caller frees the result with free(), as the binary does.
void *file_utils_get_file_data(const void *self, const std::string &filename, const char *,
                               long *size) {
    HostData data{nullptr, 0};
    ContentsBuffer buffer{contents_buffer_vtable(), &data};
    const int result =
        reinterpret_cast<GetContentsFn>(vtable_slot(self, 0x28))(self, filename, &buffer);
    if (result == 0) {
        if (size != nullptr) {
            *size = data.size;
        }
        unsigned char *bytes = data.bytes;
        data.bytes = nullptr;
        data.size = 0;
        return bytes;
    }
    if (size != nullptr) {
        *size = 0;
    }
    std::free(data.bytes);
    return nullptr;
}

// FileUtils::getDataFromFile(std::string const&), 0x725b9c. Returns a Data (bytes, size) through the
// sret pointer. The name is the caller's cached lift_string blob.
struct FileDataReturn {
    unsigned char bytes[24];
};

FileDataReturn file_utils_get_data_from_file(const void *self, const void *name) {
    const std::string filename = lift_string_to_std(name);
    long size = 0;
    unsigned char *bytes =
        static_cast<unsigned char *>(file_utils_get_file_data(self, filename, "rb", &size));
    FileDataReturn result{};
    const auto size_value = static_cast<std::uint64_t>(size);
    std::memcpy(result.bytes, &bytes, sizeof bytes);
    std::memcpy(result.bytes + 8, &size_value, sizeof size_value);
    return result;
}

// FileUtils::getSuitableFOpen(std::string const&), 0x728cf8. 8 bytes in the binary: an identity
// pass-through (no platform-specific path rewriting here, same as getOSConvertPath).
std::string file_utils_get_suitable_fopen(const void *, const std::string &path) { return path; }

// cocos2d::Data layout matches cocos2d_Data_fastSet's offsets: bytes pointer at +0, size at +8.
struct DataView {
    const unsigned char *bytes;
    long size;
};

// FileUtils::writeDataToFile(cocos2d::Data const&, std::string const&), 0x72589c. Converts the path
// through getSuitableFOpen (identity here) and writes the Data's bytes with stdio.
bool file_utils_write_data_to_file(const void *self, const DataView *data, const std::string &path) {
    // Host divergence: writes to <path>.tmp and renames it over <path>, so a crash mid-write never leaves a
    // truncated save behind.
    const std::string fopen_path = file_utils_get_suitable_fopen(self, path);
    const std::string tmp_path = fopen_path + ".tmp";
    if (std::getenv("VALKYRIE_TRACE_SAVE") != nullptr)
        std::fprintf(stderr, "save: writeDataToFile \"%s\" %ld bytes\n", fopen_path.c_str(), static_cast<long>(data != nullptr ? data->size : -1));
    std::FILE *stream = std::fopen(tmp_path.c_str(), "wb");
    if (stream == nullptr) {
        return false;
    }
    const std::size_t size = static_cast<std::size_t>(data->size);
    const bool ok = size == 0 || std::fwrite(data->bytes, size, 1, stream) == 1;
    if (std::fclose(stream) != 0 || !ok || std::rename(tmp_path.c_str(), fopen_path.c_str()) != 0) {
        std::remove(tmp_path.c_str());
        return false;
    }
    return true;
}

void file_utils_android_set_asset_manager(void *manager) {
    if (manager == nullptr) {
        std::fprintf(stderr, "[valkyrie] FileUtilsAndroid::setassetmanager received null\n");
        return;
    }
    *reinterpret_cast<void **>(&PTR_assetmanager_00bc22f8) = manager;
}

// Absolute paths go to the platform check. Relative paths exist when fullPathForFilename finds them.
bool file_utils_is_file_exist(const void *self, const std::string &path) {
    if (reinterpret_cast<IsAbsolutePathFn>(vtable_slot(self, 0x100))(self, path)) {
        return reinterpret_cast<IsFileExistFn>(vtable_slot(self, 0x150))(self, path);
    }
    const std::string full = file_utils_full_path_for_filename(self, path);  // slot 0x40, by name (see above)
    return !full.empty();
}

}  // namespace

void lift_file_utils_set_asset_manager(void *manager) {
    file_utils_android_set_asset_manager(manager);
}

static lift_fn_register lift_reg_file_utils_set_popup_notify(0x728e5cUL, reinterpret_cast<void *>(&file_utils_set_popup_notify));
static lift_fn_register lift_reg_file_utils_is_popup_notify(0x728e6cUL, reinterpret_cast<void *>(&file_utils_is_popup_notify));
static lift_fn_register lift_reg_file_utils_android_is_absolute_path(
    0x5f4eecUL, reinterpret_cast<void *>(&file_utils_android_is_absolute_path));
static lift_fn_register lift_reg_file_utils_get_new_filename(
    0x726094UL, reinterpret_cast<void *>(&file_utils_get_new_filename));
static lift_fn_register lift_reg_file_utils_android_get_new_filename(
    0x5f4528UL, reinterpret_cast<void *>(&file_utils_android_get_new_filename));
static lift_fn_register lift_reg_file_utils_android_is_file_exist(
    0x5f4bbcUL, reinterpret_cast<void *>(&file_utils_android_is_file_exist));
static lift_fn_register lift_reg_file_utils_is_file_exist(
    0x727fa4UL, reinterpret_cast<void *>(&file_utils_is_file_exist));
static lift_fn_register lift_reg_file_utils_get_full_path_for_directory_and_filename(
    0x727e54UL, reinterpret_cast<void *>(&file_utils_get_full_path_for_directory_and_filename));
static lift_fn_register lift_reg_file_utils_get_path_for_filename(
    0x726190UL, reinterpret_cast<void *>(&file_utils_get_path_for_filename));

static lift_fn_register lift_reg_file_utils_android_get_contents(
    0x5f4fccUL, reinterpret_cast<void *>(&file_utils_android_get_contents));
static lift_fn_register lift_reg_file_utils_get_file_data(
    0x725e38UL, reinterpret_cast<void *>(&file_utils_get_file_data));
static lift_fn_register lift_reg_file_utils_get_data_from_file(
    0x725b9cUL, reinterpret_cast<void *>(&file_utils_get_data_from_file));

// The registered entry: translated game code passes the path as the game's own std::string (Android libc++ layout),
// not the host's; it is converted first. Hand ports holding a host std::string call
// valkyrie_file_utils_write_data_to_file instead (lift/debugs_save_binary_port.cpp). Before this the autosave's
// writer (Debugs::saveBinaryThreadFunc's thread entry, asm2c) handed its game string to the host-string version and
// wrote to a garbage path, so slot 0 was never saved.
// For hand ports with a host std::string (data: a cocos2d::Data view, bytes pointer then size).
bool valkyrie_file_utils_write_data_to_file(const void *self, const void *data, const std::string &path) {
    return file_utils_write_data_to_file(self, static_cast<const DataView *>(data), path);
}
bool file_utils_write_data_to_file_game(const void *self, const DataView *data, const void *game_path) {
    return file_utils_write_data_to_file(self, data, lift_string_to_std(game_path));
}
static lift_fn_register lift_reg_file_utils_write_data_to_file(
    0x72589cUL, reinterpret_cast<void *>(&file_utils_write_data_to_file_game));
static lift_fn_register lift_reg_file_utils_android_set_asset_manager(
    0x5f41e4UL, reinterpret_cast<void *>(&file_utils_android_set_asset_manager));

// Table entries for FileUtils virtuals that translated code calls through the vtable (Lib_FileManager's file
// helpers, Debugs::deleteBinary, the save writer, SpriteFrameCache): their strings are in the game's layout (NDK
// libc++), both the arguments and a std::string result written through x8, so these entries convert. The host
// ports above keep host std::string for host callers, which call them by name.
struct GameString {
    unsigned char bytes[24];  // returned through x8 (larger than 16 bytes), as the original's sret std::string
};

GameString game_string(const std::string &text) {
    GameString out{};
    lift_string_assign(reinterpret_cast<lift_string *>(&out), text.data(), text.size());
    return out;
}

// FileUtils::fullPathForFilename(std::string const&) const, 0x726560 (slot 0x40).
GameString file_utils_full_path_for_filename_game(const void *self, const void *filename) {
    return game_string(file_utils_full_path_for_filename(self, lift_string_to_std(filename)));
}

// FileUtils::getSuitableFOpen(std::string const&) const, 0x728cf8 (slot 0xe0): identity.
GameString file_utils_get_suitable_fopen_game(const void *, const void *path) {
    return game_string(lift_string_to_std(path));
}

// FileUtils::removeFile(std::string const&), 0x728b90 (slot 0x120; not registered before, so Debugs::deleteBinary
// aborted): remove(), true on success, as cocos2d's FileUtils does.
bool file_utils_remove_file_game(const void *, const void *path) {
    const std::string p = lift_string_to_std(path);
    return !p.empty() && std::remove(p.c_str()) == 0;
}

// FileUtils::fullPathFromRelativeFile(std::string const& filename, std::string const& relativeFile), 0x726870
// (slot 0x58; not registered before): relativeFile's directory followed by getNewFilename(filename), as cocos2d.
GameString file_utils_full_path_from_relative_file_game(const void *self, const void *filename, const void *relative) {
    const std::string rel = lift_string_to_std(relative);
    const std::string name = file_utils_get_new_filename(self, lift_string_to_std(filename));
    return game_string(rel.substr(0, rel.rfind('/') + 1) + name);
}

// Host callers outside this file (Image::initWithImageFile, Debugs::saveBinary).
std::string valkyrie_file_utils_full_path(const void *self, const std::string &filename) {
    return file_utils_full_path_for_filename(self, filename);
}

static lift_fn_register lift_reg_file_utils_full_path_for_filename_game(
    0x726560UL, reinterpret_cast<void *>(&file_utils_full_path_for_filename_game));
static lift_fn_register lift_reg_file_utils_get_suitable_fopen_game(
    0x728cf8UL, reinterpret_cast<void *>(&file_utils_get_suitable_fopen_game));
static lift_fn_register lift_reg_file_utils_remove_file_game(0x728b90UL,
                                                             reinterpret_cast<void *>(&file_utils_remove_file_game));
static lift_fn_register lift_reg_file_utils_full_path_from_relative_file_game(
    0x726870UL, reinterpret_cast<void *>(&file_utils_full_path_from_relative_file_game));
