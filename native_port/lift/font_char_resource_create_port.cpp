#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// fullPathForFilename (FileUtils slot 0x40) with host strings: its table entry takes the game's layout
// (file_utils_path_port.cpp), so host code calls the host port by name.
std::string valkyrie_file_utils_full_path(const void *self, const std::string &filename);

// Hand ports of FontCharResource::create (ELF 0x3b6ce0; decompile analysis/font_res_decomp/0x4b6ce0.c) and
// fine_lib::Lib_FileManager::loadBinaryMalloc (ELF 0x2f60d8; analysis/fileman_decomp/0x3f60d8.c).
//
// create() loads the five glyph tables (fonts/texFontTableNN.bin) into the table-info slots at 0xb24138 + 8*type,
// points the other five slots at rodata tables, caches the ten font textures at 0xb24188.. through
// TextureCache::addImage, and applies one of two _TexParams blocks (rodata 0x8e7e60 for glyph sheets, 0x8ca830 for
// the number sheets). Returns true when every load succeeded.
//
// loadBinaryMalloc(out, path, type): type 0 reads through Lib_FileManager::fileNameLoadStatic (the game's own
// archive path, not ported); types 1 and 2 read through cocos2d::FileUtils (type 1 takes the path as given, type 2
// resolves it with fullPathForFilename). Stores the malloc'd bytes in *out and returns the size.

namespace {

constexpr unsigned long kFileUtilsGetInstance = 0x5f4210UL;
constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kDirectorGetTextureCache = 0x73d55cUL;
constexpr unsigned long kTextureCacheAddImage = 0x788e9cUL;
constexpr unsigned long kTexture2DSetTexParameters = 0x785264UL;
constexpr unsigned long kFullPathForFilenameSlot = 0x40;
constexpr unsigned long kGetDataFromFileSlot = 0x20;

constexpr unsigned long kTableInfoSlots = 0xb24138;
constexpr unsigned long kTextureSlots = 0xb24188;
constexpr unsigned long kGlyphTexParams = 0x8e7e60;
constexpr unsigned long kNumberTexParams = 0x8ca830;

struct FontSlot {
    unsigned index;
    const char *path;
    bool glyphSheet;
};

constexpr FontSlot kTextures[] = {
    {0, "fonts/texFontTable00_0000.png", true}, {1, "fonts/btl_num.png", false},
    {2, "fonts/camp_num_01.png", false},        {3, "fonts/texFontTable03_0000.png", true},
    {4, "fonts/btl_res_num.png", false},        {5, "fonts/camp_num_02.png", false},
    {6, "fonts/texFontTable06_0000.png", true}, {7, "fonts/camp_num_03.png", false},
    {8, "fonts/texFontTable08_0000.png", true}, {9, "fonts/texFontTable09_0000.png", true},
};

struct LoadedTable {
    unsigned index;
    const char *path;
};

constexpr LoadedTable kLoadedTables[] = {
    {0, "fonts/texFontTable00.bin"}, {3, "fonts/texFontTable03.bin"}, {6, "fonts/texFontTable06.bin"},
    {8, "fonts/texFontTable08.bin"}, {9, "fonts/texFontTable09.bin"},
};

struct RodataTable {
    unsigned index;
    unsigned long vaddr;
};

constexpr RodataTable kRodataTables[] = {
    {1, 0x8e8034}, {2, 0x8e814c}, {4, 0x8e82a0}, {5, 0x8e83a4}, {7, 0x8e84f8},
};

void *vtable_fn(const void *obj, unsigned long slot) {
    const unsigned char *vptr = *reinterpret_cast<const unsigned char *const *>(obj);
    return lift_resolve(*reinterpret_cast<const unsigned long *>(vptr + slot));
}

struct DataReturn {
    unsigned char bytes[24];
};

// Lib_FileManager::rFileNameLoadStatic(std::string const&, bool raw): the FileUtils read behind types 1 and 2.
DataReturn r_file_name_load_static(const std::string &path, bool raw) {
    void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
    std::string resolved;
    if (raw) {
        resolved = path;
    } else {
        using FullPathFn = std::string (*)(const void *, const std::string &);
        resolved = valkyrie_file_utils_full_path(fileUtils, path);
    }
    // Game-side string arguments are NDK libc++ blobs (lift_string), not host std::string (Apple's libc++ uses the
    // alternate short-string layout).
    lift_string blob;
    std::memset(blob.lift_bytes, 0, sizeof blob.lift_bytes);
    lift_string_assign(&blob, resolved.data(), resolved.size());
    using GetDataFn = DataReturn (*)(const void *, const void *);
    DataReturn data = reinterpret_cast<GetDataFn>(vtable_fn(fileUtils, kGetDataFromFileSlot))(fileUtils, &blob);
    if (blob.lift_bytes[0] & 1) {
        void *heap = nullptr;
        std::memcpy(&heap, blob.lift_bytes + 16, sizeof heap);
        std::free(heap);
    }
    return data;
}

std::uint64_t load_binary_malloc(void **out, const char *path, int type) {
    if (type == 0) {
        std::fprintf(stderr, "[valkyrie] Lib_FileManager::loadBinaryMalloc type 0 (fileNameLoadStatic) for %s is not ported\n",
                     path);
        std::abort();
    }
    DataReturn data = r_file_name_load_static(std::string(path), type == 1);
    void *bytes = nullptr;
    std::uint64_t size = 0;
    std::memcpy(&bytes, data.bytes, sizeof bytes);
    std::memcpy(&size, data.bytes + 8, sizeof size);
    *out = bytes;
    return size;
}

void **slot(unsigned long base, unsigned index) {
    return reinterpret_cast<void **>(&LIFT_DATA_AT(base + 8UL * index));
}

bool font_char_resource_create() {
    bool ok = true;
    for (const LoadedTable &table : kLoadedTables) {
        void *bytes = nullptr;
        load_binary_malloc(&bytes, table.path, 2);
        *slot(kTableInfoSlots, table.index) = bytes;
        ok = ok && bytes != nullptr;
    }
    for (const RodataTable &table : kRodataTables) {
        *slot(kTableInfoSlots, table.index) = &LIFT_DATA_AT(table.vaddr);
    }

    void *director = reinterpret_cast<void *>(lift_fcall(kDirectorGetInstance));
    void *cache = reinterpret_cast<void *>(lift_fcall(kDirectorGetTextureCache, director));
    for (const FontSlot &font : kTextures) {
        lift_string name;
        std::memset(name.lift_bytes, 0, sizeof name.lift_bytes);
        lift_string_assign(&name, font.path, std::strlen(font.path));
        void *texture = reinterpret_cast<void *>(lift_fcall(kTextureCacheAddImage, cache, &name));
        if (name.lift_bytes[0] & 1) {
            void *heap = nullptr;
            std::memcpy(&heap, name.lift_bytes + 16, sizeof heap);
            std::free(heap);
        }
        *slot(kTextureSlots, font.index) = texture;
        if (texture == nullptr) {
            ok = false;
            continue;
        }
        alignas(8) unsigned char params[16];
        std::memcpy(params, &LIFT_DATA_AT(font.glyphSheet ? kGlyphTexParams : kNumberTexParams), sizeof params);
        lift_fcall(kTexture2DSetTexParameters, texture, params);
    }
    return ok;
}

std::uint64_t font_char_resource_create_entry() {
    return font_char_resource_create() ? 1 : 0;
}

std::uint64_t load_binary_malloc_entry(void **out, const char *path, int type) {
    return load_binary_malloc(out, path, type);
}

lift_fn_register lift_reg_font_char_resource_create(0x3b6ce0UL, reinterpret_cast<void *>(&font_char_resource_create_entry));
lift_fn_register lift_reg_load_binary_malloc(0x2f60d8UL, reinterpret_cast<void *>(&load_binary_malloc_entry));

}  // namespace
