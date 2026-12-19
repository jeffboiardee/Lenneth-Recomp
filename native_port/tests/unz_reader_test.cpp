// Zip fixture test for unz_current_file_info and cocos2d_unzGetFilePos (native_port/lift/unz_reader.cpp).
// Run through CTest, or directly: unz_reader_test <archive.zip>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>
#include <string>

long unz_current_file_info(unsigned long f, unsigned long info, unsigned long offset_out,
                           unsigned long name, unsigned long name_cap, unsigned long extra,
                           unsigned long extra_cap, unsigned long comment, unsigned long comment_cap);
struct unz_file_pos_s;
int cocos2d_unzGetFilePos(void *file, unz_file_pos_s *pos);

namespace {

int failures = 0;

#define CHECK(cond)                                                      \
    do {                                                                 \
        if (!(cond)) {                                                   \
            ++failures;                                                  \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                \
    } while (0)

// Stream is a FILE* with an optional byte limit to simulate truncation.
struct Stream {
    FILE *fp;
    long limit;  // reads at or past this offset fail
};

unsigned long read_cb(void *, void *stream, void *buf, unsigned long size) {
    auto *s = static_cast<Stream *>(stream);
    long pos = std::ftell(s->fp);
    if (s->limit >= 0 && pos + static_cast<long>(size) > s->limit) {
        size = s->limit > pos ? static_cast<unsigned long>(s->limit - pos) : 0;
    }
    return std::fread(buf, 1, size, s->fp);
}

int testerror_cb(void *, void *stream) {
    return std::ferror(static_cast<Stream *>(stream)->fp);
}

long seek_cb(void *, void *stream, unsigned long offset, int origin) {
    auto *s = static_cast<Stream *>(stream);
    int whence = origin == 0 ? SEEK_SET : origin == 1 ? SEEK_CUR : SEEK_END;
    return std::fseek(s->fp, static_cast<long>(offset), whence);
}

// Field offsets from the disassembly (see unz_reader.cpp).
void set_word(unsigned char *f, std::size_t off, std::uint64_t v) { std::memcpy(f + off, &v, 8); }
void set_ptr(unsigned char *f, std::size_t off, const void *p) { std::memcpy(f + off, &p, sizeof p); }

struct Entry {
    std::uint16_t made_by, needed, flags, method, nameLen, extraLen, commentLen;
    std::uint16_t diskStart, intAttr;
    std::uint32_t dos, crc, comp, uncomp, extAttr, localOff;
    std::string name;
    std::size_t cdOff;
};

std::uint32_t u32(const std::vector<unsigned char> &b, std::size_t p) {
    return b[p] | (b[p + 1] << 8) | (b[p + 2] << 16) | (static_cast<std::uint32_t>(b[p + 3]) << 24);
}
std::uint16_t u16(const std::vector<unsigned char> &b, std::size_t p) {
    return static_cast<std::uint16_t>(b[p] | (b[p + 1] << 8));
}

// Independent central-directory parse, used as the expected values.
std::vector<Entry> parse_central_directory(const std::vector<unsigned char> &b) {
    std::vector<Entry> out;
    std::size_t eocd = b.size() - 22;
    while (u32(b, eocd) != 0x06054b50) --eocd;
    std::size_t p = u32(b, eocd + 16);
    std::uint16_t count = u16(b, eocd + 10);
    for (std::uint16_t i = 0; i < count; ++i) {
        Entry e{};
        e.cdOff = p;
        e.made_by = u16(b, p + 4);
        e.needed = u16(b, p + 6);
        e.flags = u16(b, p + 8);
        e.method = u16(b, p + 10);
        e.dos = u16(b, p + 12) | (static_cast<std::uint32_t>(u16(b, p + 14)) << 16);
        e.crc = u32(b, p + 16);
        e.comp = u32(b, p + 20);
        e.uncomp = u32(b, p + 24);
        e.nameLen = u16(b, p + 28);
        e.extraLen = u16(b, p + 30);
        e.commentLen = u16(b, p + 32);
        e.diskStart = u16(b, p + 34);
        e.intAttr = u16(b, p + 36);
        e.extAttr = u32(b, p + 38);
        e.localOff = u32(b, p + 42);
        e.name.assign(reinterpret_cast<const char *>(&b[p + 46]), e.nameLen);
        out.push_back(e);
        p += 46 + e.nameLen + e.extraLen + e.commentLen;
    }
    return out;
}

// Runs the port against one central-directory entry. Returns status and fills info/name.
long query(FILE *fp, std::size_t cd_off, long limit, std::uint64_t info[0x11], char *name,
           std::uint64_t *offset, unsigned char *f_storage) {
    static Stream s;
    s = Stream{fp, limit};
    std::memset(f_storage, 0, 0x200);
    set_ptr(f_storage, 0x08, reinterpret_cast<const void *>(&read_cb));
    set_ptr(f_storage, 0x30, reinterpret_cast<const void *>(&testerror_cb));
    set_ptr(f_storage, 0x38, nullptr);
    set_ptr(f_storage, 0x50, reinterpret_cast<const void *>(&seek_cb));
    set_ptr(f_storage, 0x60, &s);
    set_word(f_storage, 0x78, 0);
    set_word(f_storage, 0x88, cd_off);
    std::memset(name, 0, 256);
    return unz_current_file_info(reinterpret_cast<unsigned long>(f_storage),
                                 reinterpret_cast<unsigned long>(info),
                                 reinterpret_cast<unsigned long>(offset),
                                 reinterpret_cast<unsigned long>(name), 256,
                                 0, 0, 0, 0);
}

}  // namespace

int main(int argc, char **argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s archive.zip\n", argv[0]);
        return 2;
    }
    std::FILE *fp = std::fopen(argv[1], "rb");
    CHECK(fp != nullptr);
    if (!fp) return 1;
    std::vector<unsigned char> bytes;
    unsigned char chunk[4096];
    std::size_t got;
    while ((got = std::fread(chunk, 1, sizeof chunk, fp)) > 0) bytes.insert(bytes.end(), chunk, chunk + got);
    std::rewind(fp);

    auto entries = parse_central_directory(bytes);
    CHECK(!entries.empty());
    unsigned char f_storage[0x200];
    std::uint64_t info[0x11];
    char name[256];
    std::uint64_t offset = 0;

    for (const Entry &e : entries) {
        long status = query(fp, e.cdOff, -1, info, name, &offset, f_storage);
        CHECK(status == 0);
        CHECK(std::string(name) == e.name);
        CHECK(info[0] == e.made_by);
        CHECK(info[1] == e.needed);
        CHECK(info[2] == e.flags);
        CHECK(info[3] == e.method);
        CHECK(info[4] == e.dos);
        CHECK(info[5] == e.crc);
        CHECK(info[6] == e.comp);
        CHECK(info[7] == e.uncomp);
        CHECK(info[8] == e.nameLen);
        CHECK(info[9] == e.extraLen);
        CHECK(info[0xa] == e.commentLen);
        CHECK(info[0xb] == e.diskStart);
        CHECK(info[0xc] == e.intAttr);
        CHECK(info[0xd] == e.extAttr);
        CHECK(offset == e.localOff);
    }

    // Derived DOS date/time fields must be in range for every entry.
    for (const Entry &e : entries) {
        long status = query(fp, e.cdOff, -1, info, name, &offset, f_storage);
        CHECK(status == 0);
        CHECK((info[0xe] & 0xffffffffull) < 60);
        CHECK((info[0xe] >> 32) < 60);
        CHECK((info[0xf] & 0xffffffffull) < 24);
        CHECK((info[0xf] >> 32) <= 31);
    }

    // Truncating inside the first central-directory name must fail, not return success.
    {
        std::size_t cut = entries[0].cdOff + 46 + 2;
        long status = query(fp, entries[0].cdOff, static_cast<long>(cut), info, name, &offset, f_storage);
        CHECK(status != 0);
    }

    // NULL file and no current file.
    {
        CHECK(unz_current_file_info(0, 0, 0, 0, 0, 0, 0, 0, 0) == -0x66);
        std::uint64_t pos[2] = {0, 0};
        std::uint64_t file[0x20];
        std::memset(file, 0, sizeof file);
        CHECK(cocos2d_unzGetFilePos(nullptr, reinterpret_cast<unz_file_pos_s *>(pos)) == -0x66);
        CHECK(cocos2d_unzGetFilePos(file, reinterpret_cast<unz_file_pos_s *>(pos)) == -0x64);
        auto *fb = reinterpret_cast<unsigned char *>(file);
        set_word(fb, 0x90, 1);
        set_word(fb, 0x80, 5);
        set_word(fb, 0x88, 77);
        CHECK(cocos2d_unzGetFilePos(file, reinterpret_cast<unz_file_pos_s *>(pos)) == 0);
        CHECK(pos[0] == 77 && pos[1] == 5);
    }

    std::fclose(fp);
    if (failures) {
        std::fprintf(stderr, "%d check(s) failed\n", failures);
        return 1;
    }
    std::printf("unz_reader_test: %zu entries OK\n", entries.size());
    return 0;
}
