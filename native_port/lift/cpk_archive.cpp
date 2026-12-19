#include "native_port/lift/cpk_archive.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>

namespace valkyrie::cpk {

namespace {

// ---------------------------------------------------------------------------------------------
// Byte helpers (the CPK header is little-endian; the @UTF table format is big-endian throughout).
// ---------------------------------------------------------------------------------------------

std::uint32_t read_u32_le(const unsigned char *p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) | (static_cast<std::uint32_t>(p[3]) << 24);
}

std::uint16_t read_u16_be(const unsigned char *p) {
    return static_cast<std::uint16_t>((p[0] << 8) | p[1]);
}

std::uint32_t read_u32_be(const unsigned char *p) {
    return (static_cast<std::uint32_t>(p[0]) << 24) | (static_cast<std::uint32_t>(p[1]) << 16) |
           (static_cast<std::uint32_t>(p[2]) << 8) | static_cast<std::uint32_t>(p[3]);
}

std::uint64_t read_u64_be(const unsigned char *p) {
    return (static_cast<std::uint64_t>(read_u32_be(p)) << 32) | read_u32_be(p + 4);
}

// ---------------------------------------------------------------------------------------------
// @UTF table parser (CRI's self-describing binary table format). See cri_utf.c for the reference
// this follows: a table has a schema (column name/type/flag), a fixed-width row section, a string
// section, and a variable-length data section (for VLDATA/blob columns).
// ---------------------------------------------------------------------------------------------

enum ColumnFlag : unsigned char {
    kColumnFlagName = 0x10,
    kColumnFlagDefault = 0x20,
    kColumnFlagRow = 0x40,
};

enum ColumnType : unsigned char {
    kTypeUint8 = 0x00,
    kTypeSint8 = 0x01,
    kTypeUint16 = 0x02,
    kTypeSint16 = 0x03,
    kTypeUint32 = 0x04,
    kTypeSint32 = 0x05,
    kTypeUint64 = 0x06,
    kTypeSint64 = 0x07,
    kTypeFloat = 0x08,
    kTypeDouble = 0x09,
    kTypeString = 0x0a,
    kTypeVlData = 0x0b,
};

struct Column {
    unsigned char flag = 0;
    unsigned char type = 0;
    std::string name;
    std::uint32_t offset = 0;  // meaning depends on flag: schema offset (Default) or row offset (Row)
};

// A parsed @UTF table. `raw` owns every section (schema, rows, strings, data) so column values can
// be read lazily; row/column data offsets below are relative to `raw`.
struct UtfTable {
    std::vector<unsigned char> raw;
    std::uint32_t rows_offset = 0;
    std::uint32_t strings_offset = 0;
    std::uint32_t data_offset = 0;
    std::uint16_t row_width = 0;
    std::uint32_t row_count = 0;
    std::string table_name;
    std::vector<Column> columns;

    const Column *find_column(const std::string &name) const {
        for (const auto &c : columns) {
            if (c.name == name) return &c;
        }
        return nullptr;
    }

    const unsigned char *row_ptr(std::uint32_t row) const { return raw.data() + rows_offset + row * row_width; }

    std::string string_at(std::uint32_t string_table_offset) const {
        const unsigned char *s = raw.data() + strings_offset + string_table_offset;
        const unsigned char *end = raw.data() + data_offset;
        const unsigned char *term = s;
        while (term < end && *term != 0) ++term;
        return std::string(reinterpret_cast<const char *>(s), static_cast<std::size_t>(term - s));
    }

    // A column with neither the Default nor the Row flag carries no actual value (CRI's tools emit
    // these for unused optional fields, e.g. TocOffset in an ID-only/ITOC archive); such columns are
    // treated as absent rather than read as offset-0 garbage.
    static bool has_value(const Column &col) { return col.flag & (kColumnFlagDefault | kColumnFlagRow); }

    // Reads a column's value for `row` as an unsigned 64-bit integer, widening as needed. Returns
    // 0 for string/VLDATA columns, which have their own readers.
    std::uint64_t get_uint(const Column &col, std::uint32_t row) const {
        const unsigned char *p =
            (col.flag & kColumnFlagDefault) ? raw.data() + col.offset : row_ptr(row) + col.offset;
        switch (col.type) {
            case kTypeUint8:
            case kTypeSint8:
                return *p;
            case kTypeUint16:
            case kTypeSint16:
                return read_u16_be(p);
            case kTypeUint32:
            case kTypeSint32:
                return read_u32_be(p);
            case kTypeUint64:
            case kTypeSint64:
                return read_u64_be(p);
            default:
                return 0;
        }
    }

    std::string get_string(const Column &col, std::uint32_t row) const {
        const unsigned char *p =
            (col.flag & kColumnFlagDefault) ? raw.data() + col.offset : row_ptr(row) + col.offset;
        return string_at(read_u32_be(p));
    }

    // VLDATA: a (offset, size) pair where offset is relative to the table's data section.
    bool get_data(const Column &col, std::uint32_t row, const unsigned char **out_ptr, std::uint32_t *out_size) const {
        if (col.type != kTypeVlData) return false;
        const unsigned char *p =
            (col.flag & kColumnFlagDefault) ? raw.data() + col.offset : row_ptr(row) + col.offset;
        const std::uint32_t off = read_u32_be(p);
        const std::uint32_t size = read_u32_be(p + 4);
        if (data_offset + off + size > raw.size()) return false;
        *out_ptr = raw.data() + data_offset + off;
        *out_size = size;
        return true;
    }

    bool get_uint_named(const std::string &name, std::uint32_t row, std::uint64_t *out) const {
        const Column *col = find_column(name);
        if (col == nullptr || !has_value(*col)) return false;
        *out = get_uint(*col, row);
        return true;
    }

    bool get_string_named(const std::string &name, std::uint32_t row, std::string *out) const {
        const Column *col = find_column(name);
        if (col == nullptr || !has_value(*col) || col->type != kTypeString) return false;
        *out = get_string(*col, row);
        return true;
    }

    bool get_data_named(const std::string &name, std::uint32_t row, const unsigned char **out_ptr,
                        std::uint32_t *out_size) const {
        const Column *col = find_column(name);
        if (col == nullptr || !has_value(*col)) return false;
        return get_data(*col, row, out_ptr, out_size);
    }
};

// Parses the @UTF table whose header starts at `data[table_offset]`. `data` must contain the whole
// table (schema through the end of the data section); the caller slices this from the file.
bool parse_utf_table(const std::vector<unsigned char> &data, std::size_t table_offset, UtfTable *out) {
    if (table_offset + 0x20 > data.size()) return false;
    const unsigned char *base = data.data() + table_offset;
    if (std::memcmp(base, "@UTF", 4) != 0) return false;

    const std::uint32_t table_size = read_u32_be(base + 0x04) + 0x08;
    const std::uint16_t version = read_u16_be(base + 0x08);
    if (version != 0x00 && version != 0x01) return false;
    const std::uint32_t rows_offset = read_u16_be(base + 0x0a) + 0x08;
    const std::uint32_t strings_offset = read_u32_be(base + 0x0c) + 0x08;
    const std::uint32_t data_offset = read_u32_be(base + 0x10) + 0x08;
    const std::uint16_t columns = read_u16_be(base + 0x18);
    const std::uint16_t row_width = read_u16_be(base + 0x1a);
    const std::uint32_t row_count = read_u32_be(base + 0x1c);
    const std::uint32_t name_offset = read_u32_be(base + 0x14);

    if (table_offset + table_size > data.size()) return false;
    if (!(0x20 <= rows_offset && rows_offset <= strings_offset && strings_offset <= data_offset &&
          data_offset <= table_size)) {
        return false;
    }

    out->raw.assign(base, base + table_size);
    out->rows_offset = rows_offset;
    out->strings_offset = strings_offset;
    out->data_offset = data_offset;
    out->row_width = row_width;
    out->row_count = row_count;
    out->table_name = out->string_at(name_offset);
    out->columns.clear();
    out->columns.reserve(columns);

    std::uint32_t schema_offset = 0x20;
    std::uint32_t schema_default_cursor = schema_offset;  // offsets for COLUMN_FLAG_DEFAULT values
    std::uint32_t row_cursor = 0;                          // offsets for COLUMN_FLAG_ROW values
    for (std::uint16_t i = 0; i < columns; ++i) {
        if (schema_offset + 5 > rows_offset) return false;
        const unsigned char info = out->raw[schema_offset];
        const std::uint32_t name_off = read_u32_be(out->raw.data() + schema_offset + 1);
        schema_offset += 5;

        Column col;
        col.flag = info & 0xF0;
        col.type = info & 0x0F;
        if (col.flag & kColumnFlagName) {
            col.name = out->string_at(name_off);
        }

        std::uint32_t value_size = 0;
        switch (col.type) {
            case kTypeUint8:
            case kTypeSint8:
                value_size = 1;
                break;
            case kTypeUint16:
            case kTypeSint16:
                value_size = 2;
                break;
            case kTypeUint32:
            case kTypeSint32:
            case kTypeFloat:
            case kTypeString:
                value_size = 4;
                break;
            case kTypeUint64:
            case kTypeSint64:
            case kTypeVlData:
                value_size = 8;
                break;
            default:
                return false;
        }

        if (col.flag & kColumnFlagDefault) {
            col.offset = schema_default_cursor;
            schema_default_cursor += value_size;
            if (schema_default_cursor > rows_offset) return false;
        } else if (col.flag & kColumnFlagRow) {
            col.offset = row_cursor;
            row_cursor += value_size;
        }
        out->columns.push_back(std::move(col));
    }
    return true;
}

// ---------------------------------------------------------------------------------------------
// CRILAYLA decompression: a backwards LZ77 variant. The container is "CRILAYLA" (8 bytes) + LE
// uncompressed body size (4) + LE compressed payload size (4), then the compressed payload, then a
// verbatim 0x100-byte prefix copied to the front of the output.
// ---------------------------------------------------------------------------------------------

constexpr std::size_t kCrilaylaHeaderSize = 0x10;
constexpr std::size_t kCrilaylaPrefixSize = 0x100;

std::uint32_t low_mask(std::uint32_t bits) {
    if (bits == 0) return 0;
    if (bits >= 32) return 0xFFFFFFFFu;
    return (1u << bits) - 1u;
}

// Reads bits from the end of `bytes` toward the start, matching CRILAYLA's backwards bitstream.
class ReverseBitReader {
public:
    explicit ReverseBitReader(const unsigned char *bytes, std::size_t size)
        : bytes_(bytes), index_(static_cast<std::int64_t>(size) - 1) {}

    // Returns false on bitstream underflow (malformed/truncated input).
    bool read(std::uint32_t bit_count, std::uint32_t *out) {
        while (bit_count_ < bit_count) {
            const std::uint32_t bytes_to_load = ((24u - bit_count_) >> 3u) + 1u;
            bit_count_ += bytes_to_load * 8u;
            for (std::uint32_t i = 0; i < bytes_to_load; ++i) {
                if (index_ < 0) return false;
                bit_data_ = (bit_data_ << 8u) | bytes_[static_cast<std::size_t>(index_--)];
            }
        }
        *out = (bit_data_ >> (bit_count_ - bit_count)) & low_mask(bit_count);
        bit_count_ -= bit_count;
        return true;
    }

private:
    const unsigned char *bytes_;
    std::int64_t index_;
    std::uint32_t bit_count_ = 0;
    std::uint32_t bit_data_ = 0;
};

bool read_match_length(ReverseBitReader &reader, std::uint32_t *out) {
    std::uint32_t length = 0;
    if (!reader.read(2, &length)) return false;
    if (length < 3) {
        *out = length + 3;
        return true;
    }
    std::uint32_t extra = 0;
    if (!reader.read(3, &extra)) return false;
    length += extra;
    if (length < 10) {
        *out = length + 3;
        return true;
    }
    if (!reader.read(5, &extra)) return false;
    length += extra;
    if (length == 41) {
        std::uint32_t ext;
        do {
            if (!reader.read(8, &ext)) return false;
            length += ext;
        } while (ext == 255);
    }
    *out = length + 3;
    return true;
}

// Decompresses the CRILAYLA payload (everything after the 0x10-byte header, excluding the trailing
// 0x100-byte prefix) into `decompressed_body_size` bytes, preceded by the verbatim prefix.
bool decode_crilayla_payload(const unsigned char *payload, std::size_t payload_size, const unsigned char *prefix,
                             std::uint32_t decompressed_body_size, std::vector<unsigned char> *out) {
    out->assign(static_cast<std::size_t>(decompressed_body_size) + kCrilaylaPrefixSize, 0);
    std::memcpy(out->data(), prefix, kCrilaylaPrefixSize);
    if (decompressed_body_size == 0) return true;

    ReverseBitReader reader(payload, payload_size);
    std::int64_t write_index = static_cast<std::int64_t>(out->size()) - 1;

    auto write_byte = [&](unsigned char byte) {
        (*out)[static_cast<std::size_t>(write_index)] = byte;
        const bool done = write_index == static_cast<std::int64_t>(kCrilaylaPrefixSize);
        --write_index;
        return done;
    };

    while (write_index >= static_cast<std::int64_t>(kCrilaylaPrefixSize)) {
        std::uint32_t marker = 0;
        if (!reader.read(1, &marker)) return false;

        if (marker == 0) {
            std::uint32_t literal = 0;
            if (!reader.read(8, &literal)) return false;
            if (write_byte(static_cast<unsigned char>(literal))) break;
            continue;
        }

        std::uint32_t offset = 0;
        if (!reader.read(13, &offset)) return false;
        std::uint32_t length = 0;
        if (!read_match_length(reader, &length)) return false;

        std::int64_t read_index = write_index + static_cast<std::int64_t>(offset) + 3;
        while (length > 0) {
            if (read_index < static_cast<std::int64_t>(kCrilaylaPrefixSize) ||
                read_index >= static_cast<std::int64_t>(out->size())) {
                return false;
            }
            if (write_byte((*out)[static_cast<std::size_t>(read_index--)])) break;
            --length;
        }
    }
    return true;
}

bool decompress_crilayla(const std::vector<unsigned char> &src, std::vector<unsigned char> *out) {
    if (src.size() < kCrilaylaHeaderSize + kCrilaylaPrefixSize) return false;
    if (std::memcmp(src.data(), "CRILAYLA", 8) != 0) return false;

    const std::uint32_t decompressed_body_size = read_u32_le(src.data() + 0x08);
    const std::uint32_t compressed_size = read_u32_le(src.data() + 0x0c);
    if (kCrilaylaHeaderSize + static_cast<std::size_t>(compressed_size) + kCrilaylaPrefixSize > src.size()) {
        return false;
    }

    const unsigned char *payload = src.data() + kCrilaylaHeaderSize;
    const unsigned char *prefix = src.data() + kCrilaylaHeaderSize + compressed_size;
    return decode_crilayla_payload(payload, compressed_size, prefix, decompressed_body_size, out);
}

}  // namespace

namespace {

// Reads a complete @UTF table starting at absolute file offset `offset`: probes the table's own
// size field first (the format doesn't give an upper bound up front), then rereads that many bytes.
bool read_table_at(std::FILE *f, std::int64_t offset, UtfTable *out) {
    unsigned char head[0x20];
    if (std::fseek(f, offset, SEEK_SET) != 0 || std::fread(head, 1, sizeof head, f) != sizeof head) {
        return false;
    }
    if (std::memcmp(head, "@UTF", 4) != 0) return false;
    const std::uint32_t table_size = read_u32_be(head + 0x04) + 0x08;

    std::vector<unsigned char> bytes(table_size);
    if (std::fseek(f, offset, SEEK_SET) != 0 || std::fread(bytes.data(), 1, bytes.size(), f) != bytes.size()) {
        return false;
    }
    return parse_utf_table(bytes, 0, out);
}

// Reads a CPK section wrapper (TOC/ITOC/ETOC/GTOC): a 4-byte magic + 4-byte flag + 8-byte size
// header identical in shape to the outer "CPK " header, with the section's @UTF table starting
// 0x10 bytes after the section's own start (confirmed against this game's real .cpk files: the
// ITOC section at the header's ItocOffset begins with "ITOC", then "@UTF" at +0x10).
bool read_section_at(std::FILE *f, std::int64_t section_offset, UtfTable *out) {
    return read_table_at(f, section_offset + 0x10, out);
}

// Parses one of the ITOC's two ID-sorted sub-tables (DataL for small files, DataH for large ones;
// see Kuriimu2's ReadItocTable) into (id -> {compressed_size, decompressed_size}).
void collect_itoc_rows(const UtfTable &sub, std::vector<std::pair<std::uint32_t, Entry>> *out) {
    for (std::uint32_t row = 0; row < sub.row_count; ++row) {
        std::uint64_t id = 0, file_size = 0, extract_size = 0;
        if (!sub.get_uint_named("ID", row, &id)) continue;
        if (!sub.get_uint_named("FileSize", row, &file_size)) continue;
        if (!sub.get_uint_named("ExtractSize", row, &extract_size)) extract_size = file_size;
        Entry entry;
        entry.compressed_size = static_cast<std::uint32_t>(file_size);
        entry.decompressed_size = static_cast<std::uint32_t>(extract_size);
        out->emplace_back(static_cast<std::uint32_t>(id), entry);
    }
}

}  // namespace

bool Archive::open(const std::string &path) {
    entries_.clear();
    id_entries_.clear();
    path_ = path;

    std::FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) return false;

    UtfTable header;
    if (!read_table_at(f, 0x10, &header) || header.row_count == 0) {
        std::fclose(f);
        return false;
    }

    auto get_offset = [&](const char *name, std::int64_t *out_value) {
        std::uint64_t raw = 0;
        if (!header.get_uint_named(name, 0, &raw)) return false;
        *out_value = static_cast<std::int64_t>(raw);
        return true;
    };

    std::int64_t content_offset = -1, toc_offset = -1, itoc_offset = -1;
    std::uint64_t align = 1;
    get_offset("ContentOffset", &content_offset);
    get_offset("TocOffset", &toc_offset);
    get_offset("ItocOffset", &itoc_offset);
    header.get_uint_named("Align", 0, &align);
    if (align == 0) align = 1;

    bool ok = false;

    if (toc_offset >= 0) {
        // Named-TOC layout: each row carries its own filename and byte offset directly.
        UtfTable toc;
        if (read_section_at(f, toc_offset, &toc)) {
            const std::int64_t file_base =
                (content_offset >= 0) ? std::min(content_offset, toc_offset) : toc_offset;
            for (std::uint32_t row = 0; row < toc.row_count; ++row) {
                std::string name;
                std::uint64_t file_offset = 0, file_size = 0, extract_size = 0;
                if (!toc.get_string_named("FileName", row, &name) || name.empty()) continue;
                if (!toc.get_uint_named("FileOffset", row, &file_offset)) continue;
                if (!toc.get_uint_named("FileSize", row, &file_size)) continue;
                if (!toc.get_uint_named("ExtractSize", row, &extract_size)) extract_size = file_size;

                Entry entry;
                entry.offset = static_cast<std::uint64_t>(file_base) + file_offset;
                entry.compressed_size = static_cast<std::uint32_t>(file_size);
                entry.decompressed_size = static_cast<std::uint32_t>(extract_size);
                entries_[name] = entry;
            }
            ok = true;
        }
    }

    if (itoc_offset >= 0 && content_offset >= 0) {
        // ID-only ITOC layout (EnableFileName=0): entries carry an ID and sizes but no offset: the
        // byte offset of entry N is reconstructed by walking entries in ascending ID order from
        // ContentOffset, advancing by each prior entry's alignment-padded compressed size.
        UtfTable itoc;
        if (read_section_at(f, itoc_offset, &itoc) && itoc.table_name == "CpkItocInfo" && itoc.row_count > 0) {
            const unsigned char *data_l = nullptr, *data_h = nullptr;
            std::uint32_t size_l = 0, size_h = 0;
            std::vector<std::pair<std::uint32_t, Entry>> rows;

            if (itoc.get_data_named("DataL", 0, &data_l, &size_l) && size_l > 0) {
                std::vector<unsigned char> sub_bytes(data_l, data_l + size_l);
                UtfTable sub;
                if (parse_utf_table(sub_bytes, 0, &sub)) collect_itoc_rows(sub, &rows);
            }
            if (itoc.get_data_named("DataH", 0, &data_h, &size_h) && size_h > 0) {
                std::vector<unsigned char> sub_bytes(data_h, data_h + size_h);
                UtfTable sub;
                if (parse_utf_table(sub_bytes, 0, &sub)) collect_itoc_rows(sub, &rows);
            }

            std::sort(rows.begin(), rows.end(),
                      [](const auto &a, const auto &b) { return a.first < b.first; });

            std::uint64_t file_offset = static_cast<std::uint64_t>(content_offset);
            for (auto &[id, entry] : rows) {
                entry.offset = file_offset;
                id_entries_[id] = entry;
                file_offset = (file_offset + entry.compressed_size + (align - 1)) & ~(align - 1);
            }
            ok = ok || !rows.empty();
        }
    }

    if (!ok) {
        std::fclose(f);
        return false;
    }

    file_ = f;
    return true;
}

const Entry *Archive::find(const std::string &filename) const {
    auto it = entries_.find(filename);
    return it == entries_.end() ? nullptr : &it->second;
}

const Entry *Archive::find_by_id(std::uint32_t id) const {
    auto it = id_entries_.find(id);
    return it == id_entries_.end() ? nullptr : &it->second;
}

std::vector<unsigned char> Archive::read(const Entry &entry) const {
    std::vector<unsigned char> raw(entry.compressed_size);
    if (file_ == nullptr) return {};
    std::FILE *f = static_cast<std::FILE *>(file_);
    if (std::fseek(f, static_cast<long>(entry.offset), SEEK_SET) != 0) return {};
    if (std::fread(raw.data(), 1, raw.size(), f) != raw.size()) return {};

    if (entry.compressed_size == entry.decompressed_size) {
        return raw;
    }
    std::vector<unsigned char> out;
    if (!decompress_crilayla(raw, &out)) return {};
    return out;
}

}  // namespace valkyrie::cpk
