// Hand ports of the zlib 1.2.8 unzip reader routines in libMyGame.so:
//   FUN_00896b48 (unzGetCurrentFileInfo64, Ghidra 0x896b48) and cocos2d::unzGetFilePos (0x897c90).
// The unzFile layout is not declared anywhere, so fields are read at the byte offsets the
// disassembly uses.
#include <cstddef>
#include <cstdint>

struct unz_file_pos_s;

namespace {

using Word = std::uint64_t;

constexpr long kErrNullFile = -0x66;
constexpr long kErrBadSignature = -0x67;
constexpr long kErrNoCurrentFile = -0x64;

using read_fn = unsigned long (*)(void *opaque, void *stream, void *buf, unsigned long size);
using testerror_fn = int (*)(void *opaque, void *stream);
using seek_fn = long (*)(void *opaque, void *stream, unsigned long offset, int origin);

constexpr int kSeekSet = 0;
constexpr int kSeekCur = 1;

template <class T>
T &field(void *f, std::size_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(f) + off);
}

void *opaque_of(void *f) { return field<void *>(f, 0x38); }
void *stream_of(void *f) { return field<void *>(f, 0x60); }

unsigned long read_bytes(void *f, void *buf, unsigned long n) {
    return reinterpret_cast<read_fn>(field<void *>(f, 0x08))(opaque_of(f), stream_of(f), buf, n);
}

bool read_error(void *f) {
    return reinterpret_cast<testerror_fn>(field<void *>(f, 0x30))(opaque_of(f), stream_of(f)) != 0;
}

// call_zseek64 (Ghidra 0x8d963c) tail-calls f+0x20 when set, otherwise f+0x50, with the
// caller's arguments unchanged.
long seek(void *f, unsigned long offset, int origin) {
    void *target = field<void *>(f, 0x20);
    if (!target) {
        target = field<void *>(f, 0x50);
    }
    return reinterpret_cast<seek_fn>(target)(opaque_of(f), stream_of(f), offset, origin);
}

// Reads `nbytes` little-endian bytes. A short read reuses the previous byte unless the stream
// reports an error, which zeroes the value and fails. Ghidra 0x898a84 (4 bytes) and 0x898c08 (8).
int read_le(void *f, int nbytes, Word &value) {
    value = 0;
    unsigned char prev = 0;
    for (int k = 0; k < nbytes; ++k) {
        unsigned char b = 0;
        if (read_bytes(f, &b, 1) == 1) {
            prev = b;
        } else if (read_error(f)) {
            value = 0;
            return -1;
        }
        value |= static_cast<Word>(prev) << (8 * k);
    }
    return 0;
}

}  // namespace

long unz_current_file_info(unsigned long f_word, unsigned long info_word,
                                        unsigned long offset_word, unsigned long name_word,
                                        unsigned long name_cap, unsigned long extra_word,
                                        unsigned long extra_cap, unsigned long comment_word,
                                        unsigned long comment_cap) {
    void *f = reinterpret_cast<void *>(f_word);
    Word *info = reinterpret_cast<Word *>(info_word);
    Word *offset_out = reinterpret_cast<Word *>(offset_word);
    char *name = reinterpret_cast<char *>(name_word);
    void *extra = reinterpret_cast<void *>(extra_word);
    char *comment = reinterpret_cast<char *>(comment_word);

    if (!f) {
        return kErrNullFile;
    }

    long status;
    Word sig = 0;
    bool seek_ok = seek(f, field<Word>(f, 0x78) + field<Word>(f, 0x88), kSeekSet) == 0;
    bool sig_ok = read_le(f, 4, sig) == 0;
    if (seek_ok && sig_ok) {
        status = 0;
        if (sig != 0x2014b50) {
            status = kErrBadSignature;
        }
    } else {
        status = -1;
    }

    Word made_by, needed, flags, method, dos, crc, comp_size, uncomp_size;
    Word name_len, extra_len, comment_len, disk_start, internal_attr, external_attr, local_offset;
    // Every field is read even after an error, so the stream position matches the lifted reader.
    auto read_field = [&](int nbytes, Word &v) {
        if (read_le(f, nbytes, v) != 0) {
            status = -1;
        }
    };
    read_field(2, made_by);
    read_field(2, needed);
    read_field(2, flags);
    read_field(2, method);
    read_field(4, dos);
    read_field(4, crc);
    read_field(4, comp_size);
    read_field(4, uncomp_size);
    read_field(2, name_len);
    read_field(2, extra_len);
    read_field(2, comment_len);
    read_field(2, disk_start);
    read_field(2, internal_attr);
    read_field(4, external_attr);
    read_field(4, local_offset);

    Word name_rem = name_len;
    if (name && status == 0) {
        Word n;
        if (name_len < name_cap) {
            name[name_len] = 0;
            n = name_len;
        } else {
            n = name_cap;
        }
        if (name_cap != 0 && name_len != 0 && read_bytes(f, name, n) != n) {
            status = -1;
        }
        name_rem = name_len - n;
    }

    Word pending;
    if (!extra || status != 0) {
        pending = extra_len + name_rem;
    } else {
        Word cap = extra_cap < extra_len ? extra_cap : extra_len;
        pending = 0;
        if (name_rem != 0) {
            if (seek(f, name_rem, kSeekCur) != 0) {
                status = -1;
                pending = name_rem;
            }
        }
        pending += extra_len - cap;
        if (extra_cap != 0 && extra_len != 0 && read_bytes(f, extra, cap) != cap) {
            status = -1;
        }
    }

    if (status == 0) {
        if (extra_len != 0) {
            Word skip = pending - extra_len;
            if (seek(f, skip, kSeekCur) == 0) {
                pending = 0;
            } else {
                status = -1;
                pending = skip;
            }
        }
        if (extra_len != 0) {
            // Walks the extra-field records. A zip64 record (tag 1) is skipped without a seek,
            // but the position still advances by size + 4 as in the lifted loop.
            Word pos = 0;
            do {
                Word tag = 0;
                Word size = 0;
                read_field(2, tag);
                read_field(2, size);
                if (tag != 1 && seek(f, size, kSeekCur) != 0) {
                    status = -1;
                }
                pos += size + 4;
            } while (pos < extra_len);
        }
    }

    if (comment && status == 0) {
        Word n;
        if (comment_len < comment_cap) {
            comment[comment_len] = 0;
            n = comment_len;
        } else {
            n = comment_cap;
        }
        if (pending != 0 && seek(f, pending, kSeekCur) != 0) {
            status = -1;
        }
        if (comment_cap != 0 && comment_len != 0 && read_bytes(f, comment, n) != n) {
            status = -1;
        }
    }

    if (status == 0) {
        if (info) {
            // DOS date/time: the low 16 bits hold the time and the high 16 bits hold the date.
            std::uint32_t d = static_cast<std::uint32_t>(dos);
            Word sec = static_cast<Word>((d & 0x1f) * 2);
            Word min = (d >> 5) & 0x3f;
            Word hour = (d >> 11) & 0x1f;
            Word mday = (d >> 16) & 0x1f;
            std::uint32_t mon = (d >> 21) & 0xf;
            Word year_off = (d >> 25) & 0x7f;

            info[0] = made_by;
            info[1] = needed;
            info[2] = flags;
            info[3] = method;
            info[4] = dos;
            info[5] = crc;
            info[6] = comp_size;
            info[7] = uncomp_size;
            info[8] = name_len;
            info[9] = extra_len;
            info[0xa] = comment_len;
            info[0xb] = disk_start;
            info[0xc] = internal_attr;
            info[0xd] = external_attr;
            info[0xe] = sec | (min << 32);
            info[0xf] = hour | (mday << 32);
            // The low lane is mon - 1 in 32-bit arithmetic, so mon == 0 yields 0xffffffff.
            info[0x10] = static_cast<Word>(static_cast<std::uint32_t>(mon - 1)) |
                         ((year_off + 1980) << 32);
        }
        if (offset_out) {
            *offset_out = local_offset;
        }
    }
    return status;
}

// Ghidra 0x897c90. Copies [f+0x88, f+0x80] (the NEON ext swaps the two halves of [f+0x80, f+0x88]).
int cocos2d_unzGetFilePos(void *file, unz_file_pos_s *pos) {
    if (!file) {
        return static_cast<int>(kErrNullFile);
    }
    if (field<Word>(file, 0x90) == 0) {
        return static_cast<int>(kErrNoCurrentFile);
    }
    Word *out = reinterpret_cast<Word *>(pos);
    out[0] = field<Word>(file, 0x88);
    out[1] = field<Word>(file, 0x80);
    return 0;
}
