#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "native_port/lift/ndk_umap.h"

// Hand port of cocos2d::ZipFile::setFilter. The lifted body dropped the unz calls' arguments, so the
// table is rebuilt from the disassembly.

struct ZipFile;
struct unz_file_info64_s;
struct unz_file_pos_s;

// The unz bodies in generated/0x897708.c and 0x897c90.c return an int status (0 or a negative
// error), so these prototypes match what the callers read from w0. The size is the body's ulong (uint64_t), so the
// mangled names agree on every host (uint64_t is unsigned long on Linux, unsigned long long on macOS and Windows).
int cocos2d_unzGoToFirstFile64(void *file, unz_file_info64_s *info, char *name, std::uint64_t size);
int cocos2d_unzGoToNextFile64(void *file, unz_file_info64_s *info, char *name, unsigned long size);
int cocos2d_unzGetFilePos(void *file, unz_file_pos_s *pos);

namespace {

struct ZipEntryInfo {
    unsigned char pos[16];
    // The binary copies a third word from an uninitialized stack slot. It is set to 0 here.
    unsigned long long reserved;
};
static_assert(sizeof(ZipEntryInfo) == 0x18, "zip entry value size must match the lifted sink");

constexpr unsigned long kNameSize = 256;
constexpr unsigned long kInfoSize = 0x100;

using ZipEntry = ndk_umap::Entry<std::string, ZipEntryInfo>;

void clear_table(ndk_umap::Table *table) {
    ndk_umap::Link *p = table->first;
    while (p) {
        ndk_umap::Link *next = p->next;
        delete reinterpret_cast<ZipEntry *>(p);
        p = next;
    }
    if (table->buckets && table->bucket_count) {
        std::memset(table->buckets, 0, table->bucket_count * sizeof(ndk_umap::Link *));
    }
    table->first = nullptr;
    table->size = 0;
}

}  // namespace

void cocos2d_ZipFile_setFilter(ZipFile *self, void *param_1) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(self);
    void **impl = *reinterpret_cast<void ***>(bytes + 8);
    if (!impl) {
        return;
    }
    void *unzFile = *impl;
    if (!unzFile) {
        return;
    }
    ndk_umap::Table *table = reinterpret_cast<ndk_umap::Table *>(reinterpret_cast<unsigned char *>(impl) + 8);
    clear_table(table);

    const std::string &filter = *reinterpret_cast<const std::string *>(param_1);
    unsigned char info[kInfoSize] = {};
    char name[kNameSize] = {};

    int status = cocos2d_unzGoToFirstFile64(unzFile, reinterpret_cast<unz_file_info64_s *>(info), name, kNameSize);
    while (status == 0) {
        unsigned char pos[16] = {};
        if (cocos2d_unzGetFilePos(unzFile, reinterpret_cast<unz_file_pos_s *>(pos)) == 0) {
            const std::string entryName(name);
            if (entryName.size() >= filter.size() && entryName.compare(0, filter.size(), filter) == 0) {
                ZipEntryInfo value{};
                std::memcpy(value.pos, pos, sizeof(value.pos));
                ndk_umap::Entry<std::string, ZipEntryInfo> *node =
                    ndk_umap::emplace_unique(table, entryName, value);
                node->value = value;
            }
        }
        status = cocos2d_unzGoToNextFile64(unzFile, reinterpret_cast<unz_file_info64_s *>(info), name, kNameSize);
    }
}
